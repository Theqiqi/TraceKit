#include "ProcessViewModel.h"
#include "session/SessionTypes.h"
#include "infra/LogService.h"

#include <QtConcurrent>
#include <QThreadPool>
#include <QHash>
#include <QSet>
#include <QImage>
#include <QPixmap>

namespace tracekit::gui {

    ProcessViewModel::ProcessViewModel(QObject* parent)
        : QAbstractTableModel(parent)
    {
        // 限制并发线程数，防止线程风暴拖慢系统
        QThreadPool::globalInstance()->setMaxThreadCount(8);

        // 后台线程通过信号将详情传回主线程
        connect(this, &ProcessViewModel::detailReady,
                this, &ProcessViewModel::applyDetail,
                Qt::QueuedConnection);
        connect(this, &ProcessViewModel::iconLoaded,
            this, &ProcessViewModel::applyIcon,
            Qt::QueuedConnection);

        refresh();
    }

    int ProcessViewModel::rowCount(const QModelIndex&) const {
        return static_cast<int>(processes.size());
    }

    int ProcessViewModel::columnCount(const QModelIndex&) const {
        return 8; // Name, PID, PPID, CPU, Memory, Threads, Path, Priority
    }

    QVariant ProcessViewModel::data(const QModelIndex& index, int role) const {
        if (!index.isValid()) return {};

        const auto& proc = processes[index.row()];

        // Memory 列：DisplayRole 显示 "X.X MB"，UserRole 返回原始 bytes
        if (index.column() == 4) {
            if (role == Qt::UserRole)
                return QVariant::fromValue(proc.memory);
            if (role == Qt::DisplayRole) {
                double mb = proc.memory / 1024.0 / 1024.0;
                return QString("%1 MB").arg(QString::number(mb, 'f', 1));
            }
            return {};
        }

        // UserRole：数值列返回原始值（用于代理模型数值排序）
        if (role == Qt::UserRole) {
            switch (index.column()) {
            case 0: return proc.name;          // 字符串列原样返回
            case 1: return proc.pid;
            case 2: return proc.parentPid;
            case 3: return proc.cpu;
            case 5: return proc.threadCount;
            case 6: return proc.path;          // 字符串列原样返回
            case 7: return proc.priority;
            default: return {};
            }
        }

        // DecorationRole：Name 列返回图标
        if (role == Qt::DecorationRole && index.column() == 0) {
            return proc.icon;
        }

        if (role != Qt::DisplayRole) return {};

        switch (index.column()) {
        case 0: return proc.name;
        case 1: return proc.pid;
        case 2: return proc.parentPid;
        case 3: return proc.cpu;
        case 5: return proc.threadCount;
        case 6: return proc.path;
        case 7: return proc.priority;
        default: return {};
        }
    }

    QVariant ProcessViewModel::headerData(int section, Qt::Orientation orientation, int role) const {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
            switch (section) {
            case 0: return "Name";
            case 1: return "PID";
            case 2: return "PPID";
            case 3: return "CPU";
            case 4: return "Memory";
            case 5: return "Threads";
            case 6: return "Path";
            case 7: return "Priority";
            }
        }
        return {};
    }


    void ProcessViewModel::refresh() {
        // 防止并发刷新
        if (m_refreshing) {
            LOG_INFO(L"Process refresh skipped - previous refresh still in progress");
            return;
        }
        m_refreshing = true;

        auto t0 = GetTickCount64();

        tracekit::Win32Runtime rt;
        auto basics = rt.ListProcessesBasic();

        // 增量 diff 更新（不重建 model，不闪烁）
        applyBasicList(basics);

        // 异步查询详情（每个进程一个后台任务，并行执行）
        updateDetails(basics);

        auto t1 = GetTickCount64();
        LOG_INFO(L"Process refresh cost=" + std::to_wstring(t1 - t0)
                 + L" ms, count=" + std::to_wstring(basics.size()));

        m_refreshing = false;
    }

    void ProcessViewModel::applyBasicList(const std::vector<ProcessBasicInfo>& basics) {
        // 1. 构建 PID → row 映射（当前列表）
        QHash<uint32_t, int> oldIndex;
        for (int i = 0; i < static_cast<int>(processes.size()); ++i)
            oldIndex[processes[i].pid] = i;

        // 2. 新 PID 集合
        QSet<uint32_t> newPids;
        for (const auto& b : basics)
            newPids.insert(b.pid);

        // 3. 更新仍存在的进程的基本信息（threadCount / name 等）
        // 必须在删除之前执行，否则 oldIndex 中的行号会失效
        for (const auto& b : basics) {
            auto it = oldIndex.find(b.pid);
            if (it != oldIndex.end()) {
                int row = it.value();
                auto& proc = processes[row];
                bool changed = false;
                auto newName = QString::fromStdWString(b.name);
                if (proc.name != newName) { proc.name = std::move(newName); changed = true; }
                if (proc.parentPid != b.parentPid) { proc.parentPid = b.parentPid; changed = true; }
                if (proc.threadCount != b.threadCount) { proc.threadCount = b.threadCount; changed = true; }
                if (changed) {
                    QModelIndex tl = index(row, 0);
                    QModelIndex br = index(row, columnCount() - 1);
                    emit dataChanged(tl, br);
                }
            }
        }

        // 4. 删除已退出的进程（倒序，避免索引偏移）
        for (int row = static_cast<int>(processes.size()) - 1; row >= 0; --row) {
            if (!newPids.contains(processes[row].pid)) {
                m_detailRequested.remove(processes[row].pid); // 释放 PID 槽位，允许回收后重新查询
                beginRemoveRows(QModelIndex(), row, row);
                processes.erase(processes.begin() + row);
                endRemoveRows();
            }
        }

        // 5. 添加新进程
        for (const auto& b : basics) {
            if (!oldIndex.contains(b.pid)) {
                ProcessModel m;
                m.name = QString::fromStdWString(b.name);
                m.pid = b.pid;
                m.parentPid = b.parentPid;
                m.cpu = 0.0;
                m.memory = 0;
                m.threadCount = b.threadCount;
                m.priority = 0;

                int row = static_cast<int>(processes.size());
                beginInsertRows(QModelIndex(), row, row);
                processes.push_back(std::move(m));
                endInsertRows();
            }
        }
    }
    QPixmap ProcessViewModel::loadIconForPath(const std::wstring& path)
    {
        QString qpath = QString::fromStdWString(path);

        // 缓存命中
        if (m_iconCache.contains(qpath))
            return m_iconCache[qpath];

        // 异步加载图标（避免 UI 卡顿）
        QtConcurrent::run([this, qpath, path]() {
            tracekit::Win32Runtime rt;
            HICON hIcon = nullptr;

            if (!rt.GetFileIconHandle(path, hIcon)) {
                emit iconLoaded(qpath, QPixmap());
                return;
            }

            QPixmap pix = expandHICON(hIcon);
            DestroyIcon(hIcon);

            emit iconLoaded(qpath, pix);
            });

        return QPixmap(); // 先返回空图标，加载完成后刷新
    }
    QPixmap ProcessViewModel::expandHICON(HICON hIcon)
    {
        ICONINFO ii{};
        if (!GetIconInfo(hIcon, &ii))
            return QPixmap();

        BITMAP bm{};
        if (!ii.hbmColor || !GetObjectW(ii.hbmColor, sizeof(bm), &bm))
            return QPixmap();

        int width = bm.bmWidth;
        int height = bm.bmHeight;

        BITMAPINFOHEADER bih{};
        bih.biSize = sizeof(bih);
        bih.biWidth = width;
        bih.biHeight = -height;
        bih.biPlanes = 1;
        bih.biBitCount = 32;
        bih.biCompression = BI_RGB;

        std::vector<uint8_t> pixels(width * height * 4);

        HDC hdc = GetDC(nullptr);
        GetDIBits(hdc, ii.hbmColor, 0, height, pixels.data(),
            reinterpret_cast<BITMAPINFO*>(&bih), DIB_RGB_COLORS);
        ReleaseDC(nullptr, hdc);

        QImage img(pixels.data(), width, height, QImage::Format_ARGB32);
        return QPixmap::fromImage(img.copy());
    }

    void ProcessViewModel::updateDetails(const std::vector<ProcessBasicInfo>& basics) {
        for (const auto& b : basics) {
            if (b.pid == 0) continue;
            if (m_detailRequested.contains(b.pid)) continue;

            m_detailRequested.insert(b.pid);

            QtConcurrent::run(QThreadPool::globalInstance(), [this, b]() {
                tracekit::Win32Session session(b.pid);
                auto& procAccessor = session.Ctx().Process();

                ProcessInfo info;
                info.pid = b.pid;

                if (procAccessor.Query(info)) {
                    QString path = QString::fromStdWString(info.path);

                    // 不加载图标，只发基本信息
                    emit detailReady(info.pid, info.memory, info.cpu, info.priority, path);
                }
                else {
                    emit detailReady(b.pid, 0, 0.0, 0, QStringLiteral("N/A"));
                }
                });
        }
    }


    void ProcessViewModel::applyDetail(uint32_t pid, size_t memory, double cpu,
        uint32_t priority, const QString& path)
    {
        int row = -1;
        for (int i = 0; i < processes.size(); ++i) {
            if (processes[i].pid == pid) {
                row = i;
                break;
            }
        }
        if (row < 0) {
            m_detailRequested.remove(pid);
            return;
        }

        auto& proc = processes[row];
        proc.memory = memory;
        proc.cpu = cpu;
        proc.priority = priority;
        proc.path = path;

        // 图标缓存命中
        if (m_iconCache.contains(path)) {
            proc.icon = m_iconCache[path];
        }
        else {
            // 异步加载图标
            loadIconForPath(path.toStdWString());
        }

        emit dataChanged(index(row, 0), index(row, columnCount() - 1));
    }


    void ProcessViewModel::applyIcon(const QString& path, const QPixmap& pix)
    {
        m_iconCache[path] = pix;

        // 更新所有使用该图标的行
        for (int i = 0; i < processes.size(); ++i) {
            if (processes[i].path == path) {
                processes[i].icon = pix;
                emit dataChanged(index(i, 0), index(i, 0));
            }
        }
    }


} // namespace tracekit::gui
