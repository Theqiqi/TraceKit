#pragma once
#include <QObject>
#include <QVector>
#include <QString>
#include "session/SessionTypes.h"

namespace tracekit::gui {

class HexViewModel : public QObject {
    Q_OBJECT
public:
    explicit HexViewModel(QObject* parent = nullptr);

    void setSession(tracekit::Win32Session* session);
    void setAddress(uintptr_t addr);
    void refresh();

    struct Row {
        QString address;
        QString hex;
        QString ascii;
    };

    const QVector<Row>& rows() const { return m_rows; }
    uintptr_t address() const { return m_address; }
    size_t pageBytes() const { return m_count; }

signals:
    void updated();

private:
    tracekit::Win32Session* m_session = nullptr;
    uintptr_t m_address = 0;
    size_t m_count = 256;

    QVector<Row> m_rows;
};

} // namespace tracekit::gui
