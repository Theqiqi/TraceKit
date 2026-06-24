#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QToolBar>
#include <QAction>
#include <memory>
#include "session/SessionTypes.h"

namespace tracekit::gui {
    class ProcessPage;
    class DisassemblyPage;
    class ModulePage;
    class HexPage;
    class WatchPage;
}

namespace tracekit {

    class MainWindow : public QMainWindow {
        Q_OBJECT
    public:
        explicit MainWindow(QWidget* parent = nullptr);
        ~MainWindow();

    private slots:
        void onAttachProcess(int pid);
        void onDetach();

    private:
        void setupToolbar();
        void setupPages();
        void enterAttachedMode();
        void enterDetachedMode();

        QTabWidget* tabs = nullptr;

        // ProcessPage is permanent; detail pages are created/destroyed per session
        gui::ProcessPage* processPage = nullptr;
        gui::DisassemblyPage* disasmPage = nullptr;
        gui::ModulePage*    modulePage  = nullptr;
        gui::HexPage*       hexPage     = nullptr;
        gui::WatchPage*     watchPage   = nullptr;

        // Toolbar
        QToolBar* toolbar   = nullptr;
        QAction*  actDetach = nullptr;

        // Session — owns the Win32 handle
        std::unique_ptr<Win32Session> m_session;
    };

} // namespace tracekit
