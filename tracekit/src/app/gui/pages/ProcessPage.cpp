#include "ProcessPage.h"
#include <QHeaderView>
#include <QHBoxLayout>

namespace tracekit::gui {

    ProcessPage::ProcessPage(QWidget* parent)
        : QWidget(parent),
        tableView(new QTableView(this)),
        viewModel(new ProcessViewModel(this))
    {
        // Proxy model for filtering
        proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(viewModel);
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1); // Default: AllColumns

        // 绑定 Proxy Model 到表格
        tableView->setModel(proxyModel);

        // 表格属性
        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableView->horizontalHeader()->setStretchLastSection(true);

        // 底部工具栏
        auto* toolbar = new QWidget(this);
        auto* hLayout = new QHBoxLayout(toolbar);
        hLayout->setContentsMargins(0, 0, 0, 0);

        filterColumnCombo = new QComboBox(toolbar);
        filterColumnCombo->addItem("AllColumns", -1);
        filterColumnCombo->addItem("Name", 2);
        filterColumnCombo->addItem("PID", 0);
        filterColumnCombo->addItem("PPID", 1);
        filterColumnCombo->addItem("Memory", 3);
        filterColumnCombo->addItem("CPU", 4);
        filterColumnCombo->addItem("Priority", 5);
        filterColumnCombo->addItem("Path", 6);
        filterColumnCombo->addItem("Threads", 7);
        filterColumnCombo->setCurrentIndex(0); // Default: AllColumns

        filterEdit = new QLineEdit(toolbar);
        filterEdit->setPlaceholderText("Filter...");

        hLayout->addWidget(filterColumnCombo);
        hLayout->addWidget(filterEdit);
        hLayout->addStretch();

        // 连接筛选信号
        connect(filterEdit, &QLineEdit::textChanged,
                proxyModel, &QSortFilterProxyModel::setFilterFixedString);

        connect(filterColumnCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) {
                    int col = filterColumnCombo->currentData().toInt();
                    proxyModel->setFilterKeyColumn(col);
                });

        // 布局
        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        layout->addWidget(toolbar);
        setLayout(layout);
    }

} // namespace tracekit::gui
