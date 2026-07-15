#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QToolBar>
#include <memory>

#include "session/SessionTypes.h"   // using Session = Win32Session;

namespace tracekit {

    namespace gui {
        class ProcessPage;
        class DisassemblyPage;
        class ModulePage;
        class HexPage;
        class WatchPage;
    }

    class MainWindow : public QMainWindow {
        Q_OBJECT
    public:
        explicit MainWindow(QWidget* parent = nullptr);
        ~MainWindow();

    private:
        void setupPages();
        void setupToolbar();

        void enterAttachedMode();
        void enterDetachedMode();

    private slots:
        void onAttachProcess(int pid);
        void onDetach();

    private:
        // UI
        QTabWidget* tabs = nullptr;
        QToolBar* toolbar = nullptr;
        QAction* actDetach = nullptr;

        // Pages
        gui::ProcessPage* processPage = nullptr;
        gui::DisassemblyPage* disasmPage = nullptr;
        gui::ModulePage* modulePage = nullptr;
        gui::HexPage* hexPage = nullptr;
        gui::WatchPage* watchPage = nullptr;

        // Session（统一类型）
        std::unique_ptr<tracekit::Session> m_session;
        int m_lastPid = -1;
    };

} // namespace tracekit
