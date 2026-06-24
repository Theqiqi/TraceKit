#include "ModulePage.h"
#include "widgets/TableStyleHelper.h"

namespace tracekit::gui {

    ModulePage::ModulePage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new ModuleViewModel(this);

        // proxyModel（排序 + 筛选）
        proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(viewModel);
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1);

        setupTable();
        setupContextMenu();
        setupToolbar();
        setupConnections();

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        layout->addWidget(toolbar);   // 工具栏在下方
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

        // 双击跳转到 Hex 页
        connect(tableView, &QTableView::doubleClicked, this, [this](const QModelIndex& idx) {
            int row = proxyModel->mapToSource(idx).row();
            if (row >= 0)
                emit moduleSelected(viewModel->moduleBase(row));
        });

        // 右键菜单触发
        tableView->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(tableView, &QTableView::customContextMenuRequested,
                this, &ModulePage::onContextMenuRequested);
    }

    void ModulePage::setupToolbar()
    {
        toolbar = new QWidget(this);
        auto* h = new QHBoxLayout(toolbar);
        h->setContentsMargins(0, 0, 0, 0);

        // 列选择器
        filterColumnCombo = new QComboBox(toolbar);
        filterColumnCombo->addItem("AllColumns", -1);
        filterColumnCombo->addItem("Name", 1);
        filterColumnCombo->addItem("Base", 2);
        filterColumnCombo->addItem("Size", 3);
        filterColumnCombo->addItem("Path", 4);
        filterColumnCombo->addItem("Version", 5);
        filterColumnCombo->setCurrentIndex(0);

        // 筛选框
        filterEdit = new QLineEdit(toolbar);
        filterEdit->setPlaceholderText("Filter...");

        // Count: N
        countLabel = new QLabel("Count: 0", toolbar);

        h->addWidget(filterColumnCombo);
        h->addWidget(filterEdit, 1); // stretch filter edit to fill space
        h->addWidget(new QLabel("|", toolbar));
        h->addWidget(countLabel);
    }

    void ModulePage::setupConnections()
    {
        // 列选择器
        connect(filterColumnCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int){
                    int col = filterColumnCombo->currentData().toInt();
                    proxyModel->setFilterKeyColumn(col);
                });

        // 筛选框
        connect(filterEdit, &QLineEdit::textChanged,
                proxyModel, &QSortFilterProxyModel::setFilterFixedString);

        // 更新 Count
        connect(proxyModel, &QSortFilterProxyModel::rowsInserted,
                this, &ModulePage::updateCount);
        connect(proxyModel, &QSortFilterProxyModel::rowsRemoved,
                this, &ModulePage::updateCount);
        connect(proxyModel, &QSortFilterProxyModel::modelReset,
                this, &ModulePage::updateCount);
    }

    void ModulePage::updateCount()
    {
        countLabel->setText(QString("Count: %1").arg(proxyModel->rowCount()));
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
        updateCount();
    }

} // namespace tracekit::gui
