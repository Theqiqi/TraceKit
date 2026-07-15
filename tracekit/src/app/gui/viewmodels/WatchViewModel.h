#pragma once
#include <QObject>
#include <QVector>
#include "models/WatchModel.h"
#include "session/SessionTypes.h"   // using Session = Win32Session;

namespace tracekit::gui {

    struct WatchInfo {
        QString description;
        QString baseAddress;
        QString type;
        std::vector<uintptr_t> chain;   // ✅ 改成 std::vector
        bool hex = true;
        bool isSigned = false;

        int length = 0;
        QString encoding;
    };


    class WatchViewModel : public QObject {
        Q_OBJECT
    public:
        explicit WatchViewModel(QObject* parent = nullptr);

        // MainWindow 在 attach 后调用
        void setSession(tracekit::Session* session) { m_session = session; };

        tracekit::Session* session() const { return m_session; }
        int count() const { return m_items.size(); }
        const WatchModel& item(int index) const { return m_items[index]; }
        bool isActive(int index) const { return m_items[index].active; }

    public slots:
        void requestAddWatch();
        void requestRemoveWatch(int index);
        void requestToggleActive(int index);
        void requestWriteValue(int index, const QString& newValue);
        void requestChangeType(int index, const QString& newType);
        void requestChangeTypeEx(int index, const QString& newType,
                                 int length, const QString& encoding);
        void requestChangeTypeFull(int index, const QString& type,
                                   bool hex, bool isSigned,
                                   int length, const QString& encoding);
        void requestChangeDescription(int index, const QString& desc);
        void confirmAddWatch(const WatchInfo& info);
        void applyEdit(int index, const WatchInfo& info);

    signals:
        void addWatchDialogRequested();
        void updated();

    public:
        void refresh();

        // ---- Reused by AddWatchDialog for live value preview (business logic, not View) ----
        void evaluateItem(WatchModel& item);
        uintptr_t getModuleBase() const;
        uintptr_t readPointerValue(uintptr_t addr, bool* ok = nullptr) const;

        // ---- ViewModel API for AddWatchDialog (pure computation, returns result) ----
        QString computeValue(uintptr_t baseAddr, const QString& type,
                             bool hex, bool isSigned,
                             int length, const QString& encoding);

        // ---- Hex address parsing utility (moved from AddWatchDialog) ----
        static uintptr_t parseHexAddr(const QString& s, bool* ok = nullptr);

    private:
        uint64_t readValue(uintptr_t addr, int byteSize);
        int typeByteSize(const QString& type) const;
        QString formatValue(uint64_t raw, const WatchModel& item) const;

    private:
        tracekit::Session* m_session = nullptr;   // 统一 Session 类型
        QVector<WatchModel> m_items;
    };

} // namespace tracekit::gui
