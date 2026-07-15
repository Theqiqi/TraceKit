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
#include "viewmodels/WatchViewModel.h"
#include "viewmodels/PointerChainViewModel.h"

namespace tracekit::gui {

    struct WatchModel;

    class AddWatchDialog : public QDialog {
        Q_OBJECT
    public:
        explicit AddWatchDialog(QWidget* parent = nullptr);

        void setViewModel(WatchViewModel* vm) { m_vm = vm; }

        WatchInfo result() const;
        void loadFrom(const WatchModel& m);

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

        // --- FormArea 子函数 ---
        void buildAddressRow(QFormLayout* form);
        void buildDescriptionRow(QFormLayout* form);
        void buildValueRow(QFormLayout* form);
        void buildTypeRow(QFormLayout* form);
        void buildLengthRow(QFormLayout* form);
        void buildEncodingRow(QFormLayout* form);
        void connectTypeBehavior();

        // --- Pointer chain ---
        void addChainRow(int offset);
        void refreshGridPositions();

        // --- View: collect UI data → ViewModel ---
        std::vector<uintptr_t> collectOffsets() const;

        // --- View: render ViewModel results → UI ---
        void renderStepsToUI(const std::vector<PointerStep>& steps);
        static QString hex(uintptr_t v);

        // --- View: coordinate ViewModel calls + render ---
        void updatePointerPreview();
        void updateValuePreview();

    private:
        // --- 基础字段 ---
        QLineEdit* addrEdit = nullptr;
        QLineEdit* descEdit = nullptr;
        QLineEdit* valueEdit = nullptr;
        QComboBox* typeCombo = nullptr;

        // --- Array / String 扩展字段 ---
        QLabel* lengthLabel = nullptr;
        QLineEdit* arrayLengthEdit = nullptr;

        QWidget* stringEncodingRow = nullptr;
        QComboBox* stringEncodingCombo = nullptr;

        // --- Checkboxes ---
        QCheckBox* pointerCheck = nullptr;
        QCheckBox* hexCheck = nullptr;
        QCheckBox* signedCheck = nullptr;

        // --- Pointer chain UI ---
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
        WatchViewModel* m_vm = nullptr;
    };

} // namespace tracekit::gui
