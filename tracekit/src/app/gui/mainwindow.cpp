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

    MainWindow::~MainWindow()
    {
    }

    void MainWindow::setupPages()
    {
        tabs = new QTabWidget(this);

        // 初始状态：只显示 Processes 页
        processPage = new gui::ProcessPage(this);
        tabs->addTab(processPage, "Processes");

        connect(processPage, &gui::ProcessPage::processAttached,
                this, &MainWindow::onAttachProcess);

        setCentralWidget(tabs);
    }

    void MainWindow::setupToolbar()
    {
        toolbar = new QToolBar("Main", this);
        toolbar->setMovable(false);

        actDetach = toolbar->addAction("Detach");
        actDetach->setVisible(false);

        connect(actDetach, &QAction::triggered, this, &MainWindow::onDetach);

        addToolBar(Qt::TopToolBarArea, toolbar);
    }

    void MainWindow::onAttachProcess(int pid)
    {
        m_session = std::make_unique<Win32Session>(static_cast<uint32_t>(pid));
        enterAttachedMode();
    }

    void MainWindow::onDetach()
    {
        m_session.reset();
        enterDetachedMode();
    }

    void MainWindow::enterAttachedMode()
    {
        // 先清理旧详情页（处理重复附加的情况）
        enterDetachedMode();

        // 创建所有详情页并添加到标签栏
        auto* disasmPage = new gui::DisassemblyPage(this);
        auto* modulePage = new gui::ModulePage(this);
        auto* hexPage    = new gui::HexPage(this);
        auto* watchPage  = new gui::WatchPage(this);

        // 加载 session 到 ModulePage
        modulePage->setSession(m_session.get());

        tabs->addTab(disasmPage, "Disassembly");
        tabs->addTab(modulePage,  "Modules");
        tabs->addTab(hexPage,     "Hex View");
        tabs->addTab(watchPage,   "Watch");

        actDetach->setVisible(true);
        tabs->setCurrentWidget(disasmPage);
    }

    void MainWindow::enterDetachedMode()
    {
        // 移除并销毁除 Processes 外的所有标签页（倒序删除避免索引偏移）
        while (tabs->count() > 1) {
            QWidget* w = tabs->widget(1);
            tabs->removeTab(1);
            delete w;
        }

        actDetach->setVisible(false);
        tabs->setCurrentWidget(processPage);
    }

} // namespace tracekit
