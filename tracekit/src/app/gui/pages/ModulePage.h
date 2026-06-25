#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QSortFilterProxyModel>
#include <QMenu>
#include <QAction>
#include <QClipboard>
#include <QApplication>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include "viewmodels/ModuleViewModel.h"
#include "session/SessionTypes.h"   // using Session = Win32Session;

namespace tracekit::gui {

    class ModulePage : public QWidget {
        Q_OBJECT

    public:
        explicit ModulePage(QWidget* parent = nullptr);

        ModuleViewModel* getViewModel() const { return viewModel; }

    signals:
        void dumpModule(const QString& path);
        void loadModule();
        void openFileLocation(const QString& path);
        void showProperties(const QString& path);
        void moduleSelected(uintptr_t base);

    private slots:
        void onContextMenuRequested(const QPoint& pos);
        void updateCount();

    private:
        void setupTable();
        void setupContextMenu();
        void setupToolbar();
        void setupConnections();
        int currentRow() const;
        void copyColumn(int col);

        QTableView* tableView = nullptr;
        ModuleViewModel* viewModel = nullptr;
        QSortFilterProxyModel* proxyModel = nullptr;

        QWidget* toolbar = nullptr;
        QComboBox* filterColumnCombo = nullptr;
        QLineEdit* filterEdit = nullptr;
        QLabel* countLabel = nullptr;

        QMenu* contextMenu = nullptr;
        QMenu* copyMenu = nullptr;

        QAction* actRefresh = nullptr;
        QAction* actDumpModule = nullptr;
        QAction* actLoadModule = nullptr;
        QAction* actCopyName = nullptr;
        QAction* actCopyBase = nullptr;
        QAction* actCopySize = nullptr;
        QAction* actCopyPath = nullptr;
        QAction* actCopyVersion = nullptr;
        QAction* actOpenLocation = nullptr;
        QAction* actProperties = nullptr;
    };

} // namespace tracekit::gui
