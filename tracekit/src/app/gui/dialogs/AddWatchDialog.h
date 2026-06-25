#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QVector>
#include "../viewmodels/WatchViewModel.h"  // for WatchInfo

namespace tracekit::gui {

    class AddWatchDialog : public QDialog {
        Q_OBJECT
    public:
        explicit AddWatchDialog(QWidget* parent = nullptr);

        WatchInfo result() const;

    private slots:
        void onPointerToggled(bool checked);
        void onAddOffset();
        void onRemoveOffset();

    private:
        // --- UI 构建拆分 ---
        void buildFormArea(QVBoxLayout* main);
        void buildCheckRow(QVBoxLayout* main);
        void buildPointerArea(QVBoxLayout* main);
        void buildButtons(QVBoxLayout* main);

        // --- Pointer chain ---
        void addChainRow(int offset);

    private:
        // 原有成员变量保持不变
        QLineEdit* addrEdit = nullptr;
        QLineEdit* descEdit = nullptr;
        QLineEdit* valueEdit = nullptr;
        QComboBox* typeCombo = nullptr;

        QCheckBox* pointerCheck = nullptr;
        QCheckBox* hexCheck = nullptr;
        QCheckBox* signedCheck = nullptr;

        QWidget* pointerArea = nullptr;
        QGridLayout* chainGrid = nullptr;
        QLineEdit* baseAddrEdit = nullptr;
        QLabel* baseExprLabel = nullptr;

        QPushButton* addOffsetBtn = nullptr;
        QPushButton* removeOffsetBtn = nullptr;

        struct ChainRowUI {
            QPushButton* decBtn;
            QLineEdit* offsetEdit;
            QPushButton* incBtn;
            QLabel* exprLabel;
        };
        QVector<ChainRowUI> chainRows;
    };


} // namespace tracekit::gui
