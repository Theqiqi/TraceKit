#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QTimer>

#include "viewmodels/WatchViewModel.h"
#include "viewmodels/WatchTableModel.h"

namespace tracekit::gui {

    class WatchPage : public QWidget {
        Q_OBJECT
    public:
        explicit WatchPage(QWidget* parent = nullptr);

        // ✔ Page 不接触 Session
        // ✔ MainWindow 会调用 viewModel->setSession()
        WatchViewModel* getViewModel() const { return viewModel; }

    private slots:
        void onContextMenu(const QPoint& pos);
        void onCellDoubleClicked(const QModelIndex& index);

        // Add Watch Dialog
        void showAddWatchDialog();

    private:
        // UI setup
        void setupTable();
        void setupTimer();
        void setupAddWatchFlow();
        void setupLayout();

        // Context menu builders
        void buildAddWatchAction(QMenu& menu);
        void buildToggleAction(QMenu& menu, int row);
        void buildRemoveAction(QMenu& menu, int row);
        void buildCopyActions(QMenu& menu, int row);

        // Helpers
        void copyCellToClipboard(int row, int col);

    private:
        WatchViewModel* viewModel = nullptr;
        WatchTableModel* tableModel = nullptr;

        QTableView* tableView = nullptr;
        QTimer* refreshTimer = nullptr;
    };

} // namespace tracekit::gui
