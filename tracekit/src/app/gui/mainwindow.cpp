#include "mainwindow.h"
#include "pages/ProcessPage.h"
#include "pages/DisassemblyPage.h"
#include "pages/ModulePage.h"
#include "pages/HexPage.h"
#include "pages/WatchPage.h"

namespace tracekit {

    MainWindow::MainWindow(QWidget* parent)
        : QMainWindow(parent)
    {
        setupPages();
        setupToolbar();

        resize(1024, 768);
        setMinimumSize(800, 600);
    }

    MainWindow::~MainWindow() = default;

    // =========================
    // Pages
    // =========================
    void MainWindow::setupPages()
    {
        tabs = new QTabWidget(this);

        processPage = new gui::ProcessPage(this);
        tabs->addTab(processPage, "Processes");

        connect(processPage, &gui::ProcessPage::processAttached,
            this, &MainWindow::onAttachProcess);

        setCentralWidget(tabs);
    }

    // =========================
    // Toolbar
    // =========================
    void MainWindow::setupToolbar()
    {
        toolbar = new QToolBar("Main", this);
        toolbar->setMovable(false);

        actDetach = toolbar->addAction("Detach");
        actDetach->setVisible(false);

        connect(actDetach, &QAction::triggered,
            this, &MainWindow::onDetach);

        addToolBar(Qt::TopToolBarArea, toolbar);
    }

    // =========================
    // Attach / Detach
    // =========================
    void MainWindow::onAttachProcess(int pid)
    {
        m_lastPid = pid;

        // 统一 Session 类型（Win32Session 或未来 DriverSession）
        m_session = std::make_unique<tracekit::Session>(pid);

        enterAttachedMode();
    }

    void MainWindow::onDetach()
    {
        m_session.reset();
        enterDetachedMode();
    }

    // =========================
    // Attached Mode
    // =========================
    void MainWindow::enterAttachedMode()
    {
        enterDetachedMode();

        disasmPage = new gui::DisassemblyPage(this);
        modulePage = new gui::ModulePage(this);
        hexPage = new gui::HexPage(this);
        watchPage = new gui::WatchPage(this);

        // 注入 Session（Page 不接触 Session）
        //disasmPage->getViewModel()->setSession(m_session.get());
        hexPage->getViewModel()->setSession(m_session.get());
        watchPage->getViewModel()->setSession(m_session.get());
        modulePage->getViewModel()->setSession(m_session.get());


        tabs->addTab(disasmPage, "Disassembly");
        tabs->addTab(modulePage, "Modules");
        tabs->addTab(hexPage, "Hex View");
        tabs->addTab(watchPage, "Watch");

        connect(watchPage, &gui::WatchPage::requestJumpToHex,
            this, [this](uintptr_t addr) {
                hexPage->jumpToAddress(addr);
                tabs->setCurrentWidget(hexPage);
            });

        connect(modulePage, &gui::ModulePage::moduleSelected,
            this, [this](uintptr_t base) {
                hexPage->jumpTo(base);
                tabs->setCurrentWidget(hexPage);
            });

        auto& mod = m_session->Ctx().Module();
        auto mainMod = mod.GetMainModule();
        hexPage->jumpTo(mainMod.base);

        actDetach->setVisible(true);
        tabs->setCurrentWidget(disasmPage);
    }

    // =========================
    // Detached Mode
    // =========================
    void MainWindow::enterDetachedMode()
    {
        while (tabs->count() > 1) {
            QWidget* w = tabs->widget(1);
            tabs->removeTab(1);
            delete w;
        }

        disasmPage = nullptr;
        modulePage = nullptr;
        hexPage = nullptr;
        watchPage = nullptr;

        actDetach->setVisible(false);
        tabs->setCurrentWidget(processPage);
    }

} // namespace tracekit
