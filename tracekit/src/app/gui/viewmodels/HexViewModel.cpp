#include "HexViewModel.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"

namespace tracekit::gui {

    HexViewModel::HexViewModel(QObject* parent)
        : QObject(parent)
    {
    }

    void HexViewModel::setSession(tracekit::Session* session)
    {
        m_session = session;
    }

    void HexViewModel::setAddress(uintptr_t addr)
    {
        m_address = addr;
        refresh();
    }

    void HexViewModel::setVisibleLines(int lines)
    {
        m_count = static_cast<size_t>(lines) * 16;
        refresh();
    }

    void HexViewModel::refresh()
    {
        if (!m_session) return;

        auto& hex = m_session->Hex();

        tracekit::HexComponent comp;
        comp.address = m_address;
        comp.count = m_count;

        if (!hex.Read(comp)) {
            m_rows.clear();
            emit updated();
            return;
        }

        auto lines = hex.GetLines(comp);

        m_rows.clear();
        m_rows.reserve(static_cast<int>(lines.size()));

        uintptr_t addr = m_address;

        for (auto& line : lines) {
            Row r;
            r.address = QString("0x%1").arg(addr, 0, 16).toUpper();
            r.hex = QString::fromStdString(hex.GetHexString(line));
            r.ascii = QString::fromStdString(hex.GetAsciiString(line));

            m_rows.push_back(r);
            addr += line.size();
        }

        emit updated();
    }

} // namespace tracekit::gui
