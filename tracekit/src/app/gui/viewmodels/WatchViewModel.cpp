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

    void WatchViewModel::requestWriteValue(int index, const QString& newValue)
    {
        if (index < 0 || index >= m_items.size() || !m_session)
            return;

        auto& m = m_items[index];
        auto& mem = m_session->Ctx().Memory();

        uintptr_t addr = m.resolvedAddr;

        if (m.type == "1 Byte")
        {
            bool ok = false;
            uint8_t v = static_cast<uint8_t>(newValue.toUInt(&ok, m.hex ? 16 : 10));
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "2 Bytes")
        {
            bool ok = false;
            uint16_t v = static_cast<uint16_t>(newValue.toUInt(&ok, m.hex ? 16 : 10));
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "4 Bytes")
        {
            bool ok = false;
            uint32_t v = newValue.toUInt(&ok, m.hex ? 16 : 10);
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "8 Bytes")
        {
            bool ok = false;
            uint64_t v = newValue.toULongLong(&ok, m.hex ? 16 : 10);
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "Float")
        {
            bool ok = false;
            float v = newValue.toFloat(&ok);
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "Double")
        {
            bool ok = false;
            double v = newValue.toDouble(&ok);
            if (ok) mem.Write(addr, v);
        }
        else if (m.type == "String")
        {
            QByteArray bytes = newValue.toUtf8();
            mem.WriteRaw(addr, bytes.constData(), static_cast<size_t>(bytes.size()));
        }
        else if (m.type == "Array of Byte")
        {
            // Input format: "12 34 AB FF"
            QByteArray bytes;
            for (auto part : newValue.split(' ', Qt::SkipEmptyParts))
                bytes.append(static_cast<char>(part.toUInt(nullptr, 16)));
            mem.WriteRaw(addr, bytes.constData(), static_cast<size_t>(bytes.size()));
        }

        refresh();
    }

    void WatchViewModel::requestChangeType(int index, const QString& newType)
    {
        requestChangeTypeEx(index, newType, /*length*/0, /*encoding*/QString{});
    }

    void WatchViewModel::requestChangeTypeEx(int index,
                                              const QString& newType,
                                              int length,
                                              const QString& encoding)
    {
        if (index < 0 || index >= m_items.size())
            return;

        auto& m = m_items[index];
        m.type     = newType;
        m.length   = length;
        m.encoding = encoding;

        // Re-read with new type immediately
        refresh();
    }

    void WatchViewModel::requestChangeTypeFull(int index,
                                               const QString& type,
                                               bool hex,
                                               bool isSigned,
                                               int length,
                                               const QString& encoding)
    {
        if (index < 0 || index >= m_items.size())
            return;

        auto& m = m_items[index];
        m.type     = type;
        m.hex      = hex;
        m.isSigned = isSigned;
        m.length   = length;
        m.encoding = encoding;

        refresh();
    }

    void WatchViewModel::requestChangeDescription(int index, const QString& desc)
    {
        if (index < 0 || index >= m_items.size())
            return;

        m_items[index].description = desc;

        // description doesn't affect read logic, just refresh UI
        emit updated();
    }

    // ============================
    // Add Watch
    // ============================
    void WatchViewModel::confirmAddWatch(const WatchInfo& info)
    {
        WatchModel m;

        // --- 基础字段 ---
        m.active = false;
        m.description = info.description;
        m.type = info.type.isEmpty() ? QStringLiteral("4 Bytes") : info.type;
        m.hex = info.hex;
        m.isSigned = info.isSigned;

        // --- 地址与指针链 ---
        bool ok = false;
        m.baseAddr = info.baseAddress.toULongLong(&ok, 16);
        m.chain = info.chain;

        // --- String / AOB 扩展 ---
        m.length = info.length;          // 新增：长度
        m.encoding = info.encoding;      // 新增：编码（String 专用）

        // --- 初始显示 ---
        m.address = QStringLiteral("0x%1").arg(m.baseAddr, 0, 16).toUpper();
        m.resolvedAddr = m.baseAddr;
        m.value = QStringLiteral("??");

        // --- 加入列表并刷新 ---
        m_items.push_back(m);
        refresh();
    }

    // ============================
    // Apply Edit (reuse AddWatchDialog as editor)
    // ============================
    void WatchViewModel::applyEdit(int index, const WatchInfo& info)
    {
        if (index < 0 || index >= m_items.size())
            return;

        auto& m = m_items[index];

        m.description = info.description.isEmpty() ? info.baseAddress : info.description;
        m.type        = info.type.isEmpty() ? QStringLiteral("4 Bytes") : info.type;
        m.hex         = info.hex;
        m.isSigned    = info.isSigned;
        m.length      = info.length;
        m.encoding    = info.encoding;

        bool ok = false;
        m.baseAddr    = info.baseAddress.toULongLong(&ok, 16);
        m.chain       = info.chain;
        m.resolvedAddr = m.baseAddr;

        m.address = QStringLiteral("0x%1").arg(m.baseAddr, 0, 16).toUpper();

        refresh();
    }

    // ============================
    // Refresh all items
    // ============================
    void WatchViewModel::refresh()
    {
        if (!m_session)
            return;

        for (auto& m : m_items)
        {
            // 1. 永远读取
            evaluateItem(m);

            // 2. 如果 active = true，则写回冻结值
            if (m.active)
            {
                uint64_t raw = readValue(m.resolvedAddr, typeByteSize(m.type));
                m_session->Ctx().Memory().Write(m.resolvedAddr, raw);
            }
        }

        emit updated();
    }


    // ============================
    // Evaluate one watch item
    // ============================
    void WatchViewModel::evaluateItem(WatchModel& m)
    {
        if (!m_session) {
            m.value = QStringLiteral("??");
            return;
        }

        auto& mem = m_session->Ctx().Memory();
        auto& pointer = m_session->Pointer();

        // -----------------------------------------
        // 0. 基础检查
        // -----------------------------------------
        if (m.baseAddr == 0) {
            m.value = "Invalid";
            return;
        }

        // -----------------------------------------
        // 1. 使用 PointerSystem 解析指针链
        // -----------------------------------------
        PointerComponent comp;
        comp.base = m.baseAddr;

        comp.offsets.clear();
        comp.offsets.reserve(m.chain.size());
        for (auto off : m.chain)
            comp.offsets.push_back(static_cast<int>(off));

        comp.valid = false;


        if (!pointer.Resolve(comp)) {
            m.resolvedAddr = 0;
            m.value = "??";
            return;
        }

        uintptr_t addr = comp.result;
        m.resolvedAddr = addr;
        m.address = QString("0x%1").arg(addr, 0, 16).toUpper();

        // -----------------------------------------
        // 2. String
        // -----------------------------------------
        if (m.type == "String")
        {
            int len = (m.length > 0 ? m.length : 64);

            QByteArray buf;
            buf.resize(len * 4); // UTF‑8 worst case

            if (!mem.ReadRaw(addr, buf.data(), buf.size())) {
                m.value = "??";
                return;
            }

            if (m.encoding == "Unicode (UTF-16)") {
                m.value = QString::fromUtf16(
                    reinterpret_cast<const char16_t*>(buf.constData()),
                    len
                );
            }
            else if (m.encoding == "UTF-8") {
                m.value = QString::fromUtf8(buf.constData(), buf.size());
            }
            else { // ANSI / Codepage
                m.value = QString::fromLocal8Bit(buf.constData(), buf.size());
            }

            return;
        }

        // -----------------------------------------
        // 3. Array of Byte
        // -----------------------------------------
        if (m.type == "Array of Byte")
        {
            int len = (m.length > 0 ? m.length : 8);

            QByteArray bytes;
            bytes.resize(len);

            mem.ReadRaw(addr, bytes.data(), len);

            QStringList parts;
            for (int i = 0; i < len; ++i)
                parts << QString("%1").arg(
                    static_cast<uint8_t>(bytes[i]),
                    2, 16, QLatin1Char('0')
                );

            m.value = parts.join(" ").toUpper();
            return;
        }

        // -----------------------------------------
        // 4. Numeric types
        // -----------------------------------------
        int byteSize = typeByteSize(m.type);
        uint64_t raw = readValue(addr, byteSize);

        // 这里用模板 Read(addr, T&) 的版本
        if (raw == 0 && !mem.Read(addr, raw)) {
            m.value = "??";
            return;
        }

        m.value = formatValue(raw, m);
    }



    uintptr_t WatchViewModel::readPointerValue(uintptr_t addr, bool* ok) const
    {
        if (!m_session) {
            if (ok) *ok = false;
            return 0;
        }

        auto& mem = m_session->Ctx().Memory();
        uintptr_t out = 0;

        if (!mem.Read(addr, out)) {
            if (ok) *ok = false;
            return 0;
        }

        if (ok) *ok = true;
        return out;
    }

    uintptr_t WatchViewModel::getModuleBase() const
    {
        if (!m_session)
            return 0;
        return m_session->Ctx().Module().GetMainModule().base;
    }

    uintptr_t WatchViewModel::parseHexAddr(const QString& s, bool* ok)
    {
        QString trimmed = s.trimmed();
        if (trimmed.startsWith(QStringLiteral("0x"), Qt::CaseInsensitive))
            trimmed = trimmed.mid(2);
        return trimmed.toULongLong(ok, 16);
    }

    // ============================
    // ViewModel API for AddWatchDialog
    // ============================
    QString WatchViewModel::computeValue(uintptr_t baseAddr, const QString& type,
                                          bool hex, bool isSigned,
                                          int length, const QString& encoding)
    {
        if (!m_session || baseAddr == 0)
            return QStringLiteral("??");

        WatchModel temp;
        temp.baseAddr = baseAddr;
        temp.type = type;
        temp.hex = hex;
        temp.isSigned = isSigned;
        temp.length = length;
        temp.encoding = encoding;

        evaluateItem(temp);
        return temp.value;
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
