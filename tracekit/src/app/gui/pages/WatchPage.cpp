#include "WatchPage.h"
#include "widgets/TableStyleHelper.h"
#include "dialogs/AddWatchDialog.h"
#include "dialogs/EditWatchTypeDialog.h"
#include "widgets/CheckBoxDelegate.h"


#include <QMenu>
#include <QApplication>
#include <QClipboard>
#include <QInputDialog>
#include <QLineEdit>

namespace tracekit::gui {

    WatchPage::WatchPage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new WatchViewModel(this);
        tableModel = new WatchTableModel(viewModel, this);

        setupTable();
        setupTimer();
        setupAddWatchFlow();
        setupLayout();
        connect(viewModel, &WatchViewModel::updated,
            tableModel, &WatchTableModel::onUpdated);

    }

    // =============================
    // UI Setup
    // =============================
    void WatchPage::setupTable()
    {
        tableView = new QTableView(this);
        tableView->setModel(tableModel);

        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);

        // Only Active column responds to clicks (checkbox delegate);
        // other columns are read-only
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableView->setItemDelegateForColumn(0, new CheckBoxDelegate(tableView));

        // 列宽、样式统一在这里
        TableStyleHelper::applyWatchColumns(tableView);

        tableView->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(tableView, &QTableView::customContextMenuRequested,
            this, &WatchPage::onContextMenu);

        connect(tableView, &QTableView::doubleClicked,
            this, &WatchPage::onCellDoubleClicked);
    }

    void WatchPage::setupTimer()
    {
        refreshTimer = new QTimer(this);
        refreshTimer->setInterval(500);
        connect(refreshTimer, &QTimer::timeout,
            viewModel, &WatchViewModel::refresh);
        refreshTimer->start();
    }

    void WatchPage::setupAddWatchFlow()
    {
        connect(viewModel, &WatchViewModel::addWatchDialogRequested,
            this, &WatchPage::showAddWatchDialog);
    }

    void WatchPage::setupLayout()
    {
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(tableView);
        setLayout(layout);
    }

    // =============================
    // Add Watch Dialog
    // =============================
    void WatchPage::showAddWatchDialog()
    {
        AddWatchDialog dlg(this);
        dlg.setViewModel(viewModel);
        if (dlg.exec() != QDialog::Accepted)
            return;

        WatchInfo info = dlg.result();
        if (!info.baseAddress.isEmpty())
            viewModel->confirmAddWatch(info);
    }

    // =============================
    // Double-Click → Edit Value
    // =============================
    void WatchPage::onCellDoubleClicked(const QModelIndex& index)
    {
        if (!index.isValid())
            return;

        int row = index.row();
        int col = index.column();

        // ============================
        // Value column → edit value
        // ============================
        if (col == 4)
        {
            QString current = index.data(Qt::DisplayRole).toString();

            bool ok = false;
            QString text = QInputDialog::getText(
                this,
                tr("Edit Value"),
                tr("New value:"),
                QLineEdit::Normal,
                current,
                &ok
            );

            if (ok)
                viewModel->requestWriteValue(row, text);

            return;
        }

        // ============================
        // Description column → edit description
        // ============================
        if (col == 1)
        {
            QString current = index.data(Qt::DisplayRole).toString();

            bool ok = false;
            QString text = QInputDialog::getText(
                this,
                tr("Edit Description"),
                tr("New description:"),
                QLineEdit::Normal,
                current,
                &ok
            );

            if (ok)
                viewModel->requestChangeDescription(row, text);

            return;
        }

        // ============================
        // Address column → edit watch (reuse AddWatchDialog)
        // ============================
        if (col == 2)
        {
            const WatchModel& m = viewModel->item(row);

            AddWatchDialog dlg(this);
            dlg.setViewModel(viewModel);
            dlg.loadFrom(m);

            if (dlg.exec() != QDialog::Accepted)
                return;

            WatchInfo info = dlg.result();
            viewModel->applyEdit(row, info);

            return;
        }

        // ============================
        // Type column → change type + format
        // ============================
        if (col == 3)
        {
            const WatchModel& m = viewModel->item(row);

            EditWatchTypeDialog dlg(this);
            dlg.loadFrom(m);

            if (dlg.exec() != QDialog::Accepted)
                return;

            QString type, encoding;
            bool hex, isSigned;
            int length;
            dlg.saveTo(type, hex, isSigned, length, encoding);

            viewModel->requestChangeTypeFull(row, type, hex, isSigned, length, encoding);
            return;
        }
    }

    // =============================
    // Context Menu
    // =============================
    void WatchPage::onContextMenu(const QPoint& pos)
    {
        QModelIndex index = tableView->indexAt(pos);
        int row = index.isValid() ? index.row() : -1;

        QMenu menu(this);

        // --- Generic cell actions ---
        if (index.isValid()) {
            QAction* copyAct = menu.addAction("Copy");
            QAction* cutAct  = menu.addAction("Cut");
            QAction* pasteAct = menu.addAction("Paste");

            menu.addSeparator();

            QAction* jumpHexAct = menu.addAction("Jump to Hex");

            QAction* chosen = menu.exec(tableView->viewport()->mapToGlobal(pos));
            if (!chosen) return;

            if (chosen == copyAct) {
                QApplication::clipboard()->setText(index.data().toString());
                return;
            }
            if (chosen == cutAct) {
                QApplication::clipboard()->setText(index.data().toString());
                viewModel->requestWriteValue(row, "0");
                return;
            }
            if (chosen == pasteAct) {
                QString text = QApplication::clipboard()->text();
                viewModel->requestWriteValue(row, text);
                return;
            }
            if (chosen == jumpHexAct) {
                uintptr_t addr = viewModel->item(row).resolvedAddr;
                emit requestJumpToHex(addr);
                return;
            }
            return;
        }

        // --- No cell selected: only Add Watch ---
        buildAddWatchAction(menu);
        menu.exec(tableView->viewport()->mapToGlobal(pos));
    }

    // =============================
    // Context Menu Actions
    // =============================
    void WatchPage::buildAddWatchAction(QMenu& menu)
    {
        QAction* act = menu.addAction("Add Watch...");
        connect(act, &QAction::triggered,
            viewModel, &WatchViewModel::requestAddWatch);
    }

} // namespace tracekit::gui
