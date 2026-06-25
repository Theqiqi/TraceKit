#include "WatchViewModel.h"
#include <cstring>

namespace tracekit::gui {

    WatchViewModel::WatchViewModel(QObject* parent)
        : QObject(parent)
    {
    }

    // ============================
    // Requests from UI
    // ============================
    void WatchViewModel::requestAddWatch()
    {
        emit addWatchDialogRequested();
    }

    void WatchViewModel::requestRemoveWatch(int index)
    {
        if (index >= 0 && index < m_items.size()) {
            m_items.removeAt(index);
            emit updated();
        }
    }

    void WatchViewModel::requestToggleActive(int index)
    {
        if (index >= 0 && index < m_items.size()) {
            m_items[index].active = !m_items[index].active;
            emit updated();
        }
    }

    // ============================
    // Add Watch
    // ============================
    void WatchViewModel::confirmAddWatch(const WatchInfo& info)
    {
        WatchModel m;

        m.active = false;
        m.description = info.description.isEmpty() ? info.baseAddress : info.description;
        m.type = info.type.isEmpty() ? QStringLiteral("4 Bytes") : info.type;
        m.hex = info.hex;
        m.isSigned = info.isSigned;

        bool ok = false;
        m.baseAddr = info.baseAddress.toULongLong(&ok, 16);
        m.chain = info.chain;

        // 初始地址显示（未解链）
        m.address = QStringLiteral("0x%1").arg(m.baseAddr, 0, 16).toUpper();

        m.value = QStringLiteral("??");

        m_items.push_back(m);
        refresh();
    }

    // ============================
    // Refresh all items
    // ============================
    void WatchViewModel::refresh()
    {
        if (!m_session)
            return;

        for (auto& m : m_items) {

            // inactive 项不读取内存
            if (!m.active) {
                m.value = QStringLiteral("??");
                continue;
            }

            evaluateItem(m);
        }

        emit updated();
    }

    // ============================
    // Evaluate one watch item
    // ============================
    void WatchViewModel::evaluateItem(WatchModel& m)
    {
        auto& mem = m_session->Ctx().Memory();

        if (m.baseAddr == 0) {
            m.value = QStringLiteral("Invalid");
            return;
        }

        uintptr_t addr = m.baseAddr;

        // Pointer chain
        for (uintptr_t off : m.chain) {
            uintptr_t next = 0;
            if (!mem.Read(addr + off, next)) {
                m.value = QStringLiteral("??");
                return;
            }
            addr = next;
            if (addr == 0) {
                m.value = QStringLiteral("nullptr");
                return;
            }
        }

        // 最终地址
        m.address = QStringLiteral("0x%1").arg(addr, 0, 16).toUpper();

        // ============================
        // String
        // ============================
        if (m.type == QStringLiteral("String")) {
            char buf[65] = {};
            for (int i = 0; i < 64; ++i) {
                uint8_t ch = 0;
                if (!mem.Read(addr + i, ch) || ch == 0)
                    break;
                buf[i] = static_cast<char>(ch);
            }
            m.value = QString::fromUtf8(buf);
            return;
        }

        // ============================
        // Array of Byte
        // ============================
        if (m.type == QStringLiteral("Array of Byte")) {
            uint8_t bytes[8] = {};
            for (int i = 0; i < 8; ++i)
                mem.Read(addr + i, bytes[i]);

            m.value = QStringLiteral("%1 %2 %3 %4 %5 %6 %7 %8")
                .arg(bytes[0], 2, 16, QLatin1Char('0'))
                .arg(bytes[1], 2, 16, QLatin1Char('0'))
                .arg(bytes[2], 2, 16, QLatin1Char('0'))
                .arg(bytes[3], 2, 16, QLatin1Char('0'))
                .arg(bytes[4], 2, 16, QLatin1Char('0'))
                .arg(bytes[5], 2, 16, QLatin1Char('0'))
                .arg(bytes[6], 2, 16, QLatin1Char('0'))
                .arg(bytes[7], 2, 16, QLatin1Char('0'));
            return;
        }

        // ============================
        // Numeric types
        // ============================
        int byteSize = typeByteSize(m.type);
        uint64_t raw = readValue(addr, byteSize);

        if (raw == 0 && !mem.Read(addr, raw)) {
            m.value = QStringLiteral("??");
            return;
        }

        m.value = formatValue(raw, m);
    }

    // ============================
    // Helpers
    // ============================
    uint64_t WatchViewModel::readValue(uintptr_t addr, int byteSize)
    {
        auto& mem = m_session->Ctx().Memory();

        uint64_t raw = 0;
        switch (byteSize) {
        case 1: { uint8_t v = 0; if (!mem.Read(addr, v)) return 0; raw = v; break; }
        case 2: { uint16_t v = 0; if (!mem.Read(addr, v)) return 0; raw = v; break; }
        case 4: { uint32_t v = 0; if (!mem.Read(addr, v)) return 0; raw = v; break; }
        default: { uint64_t v = 0; if (!mem.Read(addr, v)) return 0; raw = v; break; }
        }
        return raw;
    }

    int WatchViewModel::typeByteSize(const QString& type) const
    {
        if (type == QStringLiteral("1 Byte"))    return 1;
        if (type == QStringLiteral("2 Bytes"))   return 2;
        if (type == QStringLiteral("4 Bytes"))   return 4;
        if (type == QStringLiteral("8 Bytes"))   return 8;
        if (type == QStringLiteral("Float"))     return 4;
        if (type == QStringLiteral("Double"))    return 8;
        return 8;
    }

    QString WatchViewModel::formatValue(uint64_t raw, const WatchModel& m) const
    {
        // Float
        if (m.type == QStringLiteral("Float")) {
            float f;
            uint32_t lo = static_cast<uint32_t>(raw);
            memcpy(&f, &lo, sizeof(f));
            return QString::number(f, 'g', 6);
        }

        // Double
        if (m.type == QStringLiteral("Double")) {
            double d;
            memcpy(&d, &raw, sizeof(d));
            return QString::number(d, 'g', 15);
        }

        // Hex
        if (m.hex) {
            int byteSize = typeByteSize(m.type);
            uint64_t mask = (byteSize >= 8) ? ~0ull : ((1ull << (byteSize * 8)) - 1);
            raw &= mask;
            return QStringLiteral("0x%1").arg(raw, byteSize * 2, 16, QLatin1Char('0')).toUpper();
        }

        // Signed / Unsigned
        int byteSize = typeByteSize(m.type);
        if (m.isSigned) {
            switch (byteSize) {
            case 1: return QString::number(static_cast<int8_t>(raw));
            case 2: return QString::number(static_cast<int16_t>(raw));
            case 4: return QString::number(static_cast<int32_t>(raw));
            default:return QString::number(static_cast<int64_t>(raw));
            }
        }
        else {
            switch (byteSize) {
            case 1: return QString::number(static_cast<uint8_t>(raw));
            case 2: return QString::number(static_cast<uint16_t>(raw));
            case 4: return QString::number(static_cast<uint32_t>(raw));
            default:return QString::number(raw);
            }
        }
    }

} // namespace tracekit::gui
