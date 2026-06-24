#include "ModulePage.h"
#include "widgets/TableStyleHelper.h"

namespace tracekit::gui {

    ModulePage::ModulePage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new ModuleViewModel(this);

        proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(viewModel);
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1);

        setupTable();
        setupContextMenu();

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        setLayout(layout);
    }

    void ModulePage::setupTable()
    {
        tableView = new QTableView(this);
        tableView->setModel(proxyModel);

        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // 统一列宽布局（与 ProcessPage 风格一致，集中在 TableStyleHelper 中管理）
        TableStyleHelper::applyModuleColumns(tableView);

        // 启用排序
        tableView->setSortingEnabled(true);
        tableView->sortByColumn(0, Qt::AscendingOrder);
    }

    void ModulePage::setupContextMenu()
    {
        contextMenu = new QMenu(this);

        // --- Core Operations ---
        actRefresh = contextMenu->addAction("Refresh");
        actDumpModule = contextMenu->addAction("Dump Module...");
        actLoadModule = contextMenu->addAction("Load Module...");

        contextMenu->addSeparator();

        // --- Copy Submenu ---
        copyMenu = contextMenu->addMenu("Copy");
        actCopyName = copyMenu->addAction("Copy Name");
        actCopyBase = copyMenu->addAction("Copy Base");
        actCopySize = copyMenu->addAction("Copy Size");
        actCopyPath = copyMenu->addAction("Copy Path");
        actCopyVersion = copyMenu->addAction("Copy Version");

        contextMenu->addSeparator();

        // --- File Operations ---
        actOpenLocation = contextMenu->addAction("Open File Location");
        actProperties = contextMenu->addAction("Properties");

        // === 绑定信号 ===
        connect(actRefresh, &QAction::triggered, this, [this] {
            viewModel->refresh();
        });

        connect(actDumpModule, &QAction::triggered, this, [this] {
            int row = currentRow();
            if (row >= 0)
                emit dumpModule(viewModel->modulePath(row));
        });

        connect(actLoadModule, &QAction::triggered, this, [this] {
            emit loadModule();
        });

        connect(actCopyName, &QAction::triggered, this, [this] { copyColumn(1); });
        connect(actCopyBase, &QAction::triggered, this, [this] { copyColumn(2); });
        connect(actCopySize, &QAction::triggered, this, [this] { copyColumn(3); });
        connect(actCopyPath, &QAction::triggered, this, [this] { copyColumn(4); });
        connect(actCopyVersion, &QAction::triggered, this, [this] { copyColumn(5); });

        connect(actOpenLocation, &QAction::triggered, this, [this] {
            int row = currentRow();
            if (row >= 0)
                emit openFileLocation(viewModel->modulePath(row));
        });

        connect(actProperties, &QAction::triggered, this, [this] {
            int row = currentRow();
            if (row >= 0)
                emit showProperties(viewModel->modulePath(row));
        });

        // 右键菜单触发
        tableView->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(tableView, &QTableView::customContextMenuRequested,
                this, &ModulePage::onContextMenuRequested);
    }

    void ModulePage::onContextMenuRequested(const QPoint& pos)
    {
        QModelIndex index = tableView->indexAt(pos);
        if (!index.isValid()) return;

        tableView->selectRow(index.row());
        contextMenu->exec(tableView->viewport()->mapToGlobal(pos));
    }

    int ModulePage::currentRow() const
    {
        QModelIndex idx = tableView->currentIndex();
        return idx.isValid() ? idx.row() : -1;
    }

    void ModulePage::copyColumn(int col)
    {
        QModelIndex idx = tableView->currentIndex();
        if (!idx.isValid()) return;

        QString text = idx.sibling(idx.row(), col).data().toString();
        QApplication::clipboard()->setText(text);
    }

    void ModulePage::setSession(tracekit::Win32Session* session)
    {
        viewModel->setSession(session);
        viewModel->refresh();
    }

} // namespace tracekit::gui
