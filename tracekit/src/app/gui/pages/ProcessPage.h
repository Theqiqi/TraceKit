#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QSortFilterProxyModel>
#include <QTimer>
#include <QMenu>
#include <QAction>
#include "viewmodels/ProcessViewModel.h"

namespace tracekit::gui {

    class ProcessPage : public QWidget
    {
        Q_OBJECT

    public:
        explicit ProcessPage(QWidget* parent = nullptr);

    signals:
        void processAttached(int pid);
        void killProcess(int pid);
        void suspendProcess(int pid);
        void resumeProcess(int pid);
        void restartProcess(int pid);
        void enumThreads(int pid);
        void loadModule(int pid);
        void createDumpFull(int pid);
        void createDumpMini(int pid);
        void createDumpCustom(int pid);
        void openFileLocation(const QString& path);
        void showProperties(const QString& path);

    protected:
        bool event(QEvent* e) override;

    private:
        void setupModels();
        void setupTable();
        void setupToolbar();
        void setupConnections();
        void setupContextMenu();
        void onDoubleClicked(const QModelIndex& index);
        void onContextMenuRequested(const QPoint& pos);
        int currentPid() const;

        QTableView* tableView;
        ProcessViewModel* viewModel;
        QWidget* toolbar = nullptr;
        QComboBox* filterColumnCombo = nullptr;
        QLineEdit* filterEdit = nullptr;
        QSortFilterProxyModel* proxyModel = nullptr;
        QTimer* refreshTimer = nullptr;
        QComboBox* refreshCombo = nullptr;

        // 右键菜单
        QMenu* contextMenu = nullptr;
        QAction* actKill = nullptr;
        QAction* actSuspend = nullptr;
        QAction* actResume = nullptr;
        QAction* actRestart = nullptr;
        QAction* actEnumThreads = nullptr;
        QAction* actLoadModule = nullptr;
        QMenu* dumpMenu = nullptr;
        QAction* actDumpFull = nullptr;
        QAction* actDumpMini = nullptr;
        QAction* actDumpCustom = nullptr;
        QMenu* copyMenu = nullptr;
        QAction* actCopyName = nullptr;
        QAction* actCopyPid = nullptr;
        QAction* actCopyPath = nullptr;
        QAction* actCopyCmdline = nullptr;
        QAction* actOpenLocation = nullptr;
        QAction* actProperties = nullptr;
    };

} // namespace tracekit::gui
