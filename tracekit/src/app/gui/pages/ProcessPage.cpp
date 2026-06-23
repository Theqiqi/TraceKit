#include "ProcessPage.h"
#include "TableStyleHelper.h"
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QEvent>

namespace tracekit::gui {

    ProcessPage::ProcessPage(QWidget* parent)
        : QWidget(parent)
    {
        setupModels();
        setupTable();
        setupToolbar();
        setupConnections();

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        layout->addWidget(toolbar);
        setLayout(layout);
    }

    void ProcessPage::setupModels()
    {
        viewModel = new ProcessViewModel(this);

        proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(viewModel);
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1); // Default: AllColumns
        proxyModel->setSortRole(Qt::UserRole);  // 用 UserRole 排序（数值列按原始值排序）
    }

    void ProcessPage::setupTable()
    {
        tableView = new QTableView(this);
        tableView->setModel(proxyModel);

        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // 统一列宽布局（集中管理，便于扩展）
        TableStyleHelper::applyProcessColumns(tableView);

        // 启用排序（由 QSortFilterProxyModel 处理，默认按 Name A→Z）
        tableView->setSortingEnabled(true);
        tableView->sortByColumn(0, Qt::AscendingOrder);

        // 动态行高：根据字体自动适配
        int fontH = tableView->fontMetrics().height();
        tableView->verticalHeader()->setDefaultSectionSize(fontH + 6);
    }

    void ProcessPage::setupToolbar()
    {
        toolbar = new QWidget(this);
        auto* hLayout = new QHBoxLayout(toolbar);
        hLayout->setContentsMargins(0, 0, 0, 0);

        filterColumnCombo = new QComboBox(toolbar);
        filterColumnCombo->addItem("AllColumns", -1);
        filterColumnCombo->addItem("Name", 0);
        filterColumnCombo->addItem("PID", 1);
        filterColumnCombo->addItem("PPID", 2);
        filterColumnCombo->addItem("CPU", 3);
        filterColumnCombo->addItem("Memory", 4);
        filterColumnCombo->addItem("Threads", 5);
        filterColumnCombo->addItem("Path", 6);
        filterColumnCombo->addItem("Priority", 7);
        filterColumnCombo->setCurrentIndex(0); // Default: AllColumns

        filterEdit = new QLineEdit(toolbar);
        filterEdit->setPlaceholderText("Filter...");

        // 自动刷新
        auto* refreshLabel = new QLabel("Refresh:", toolbar);
        refreshCombo = new QComboBox(toolbar);
        refreshCombo->addItem("No Refresh", 0);
        refreshCombo->addItem("0.01s", 10);
        refreshCombo->addItem("0.1s", 100);
        refreshCombo->addItem("0.2s", 200);
        refreshCombo->addItem("0.5s", 500);
        refreshCombo->addItem("1s", 1000);
        refreshCombo->addItem("5s", 5000);
        refreshCombo->addItem("10s", 10000);
        refreshCombo->setCurrentIndex(5); // Default: 1s

        refreshTimer = new QTimer(this);

        hLayout->addWidget(filterColumnCombo);
        hLayout->addWidget(filterEdit);
        hLayout->addStretch();
        hLayout->addWidget(refreshLabel);
        hLayout->addWidget(refreshCombo);
    }

    void ProcessPage::setupConnections()
    {
        connect(filterEdit, &QLineEdit::textChanged,
                proxyModel, &QSortFilterProxyModel::setFilterFixedString);

        connect(filterColumnCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) {
                    int col = filterColumnCombo->currentData().toInt();
                    proxyModel->setFilterKeyColumn(col);
                });

        connect(refreshCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) {
                    int interval = refreshCombo->currentData().toInt();
                    if (interval == 0) {
                        refreshTimer->stop();
                    } else {
                        refreshTimer->start(interval);
                    }
                });

        connect(refreshTimer, &QTimer::timeout,
                viewModel, &ProcessViewModel::refresh);

        refreshTimer->start(1000); // Default: 1s
}

    bool ProcessPage::event(QEvent* e)
    {
        if (e->type() == QEvent::FontChange) {
            int fontH = tableView->fontMetrics().height();
            tableView->verticalHeader()->setDefaultSectionSize(fontH + 6);
        }
        return QWidget::event(e);
    }

} // namespace tracekit::gui
