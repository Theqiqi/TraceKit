#include "AddWatchDialog.h"

namespace tracekit::gui {

    AddWatchDialog::AddWatchDialog(QWidget* parent)
        : QDialog(parent)
    {
        setWindowTitle("Add Watch");

        auto* main = new QVBoxLayout(this);
        main->setSizeConstraint(QLayout::SetMinAndMaxSize);

        buildFormArea(main);
        buildCheckRow(main);
        buildPointerArea(main);
        buildButtons(main);
    }
    void AddWatchDialog::buildFormArea(QVBoxLayout* main)
    {
        auto* form = new QFormLayout();
        form->setLabelAlignment(Qt::AlignRight);

        addrEdit = new QLineEdit();
        addrEdit->setPlaceholderText("0x7FF6ABCD1234");
        form->addRow("Address:", addrEdit);

        descEdit = new QLineEdit();
        descEdit->setPlaceholderText("No description");
        form->addRow("Description:", descEdit);

        valueEdit = new QLineEdit();
        valueEdit->setPlaceholderText("???");
        valueEdit->setReadOnly(true);
        form->addRow("Value:", valueEdit);

        typeCombo = new QComboBox();
        typeCombo->addItems({ "4 Bytes", "1 Byte", "2 Bytes", "8 Bytes",
                              "Float", "Double", "String", "Array of Byte" });
        typeCombo->setCurrentText("4 Bytes");
        form->addRow("Type:", typeCombo);

        main->addLayout(form);
    }
    void AddWatchDialog::buildCheckRow(QVBoxLayout* main)
    {
        auto* row = new QHBoxLayout();
        row->setContentsMargins(0, 4, 0, 4);
        row->setSpacing(15);

        pointerCheck = new QCheckBox("Pointer");
        hexCheck = new QCheckBox("Hexadecimal");
        hexCheck->setChecked(true);
        signedCheck = new QCheckBox("Signed");

        row->addWidget(pointerCheck);
        row->addWidget(hexCheck);
        row->addWidget(signedCheck);
        row->addStretch();

        connect(pointerCheck, &QCheckBox::toggled,
            this, &AddWatchDialog::onPointerToggled);

        main->addLayout(row);
    }
    void AddWatchDialog::buildPointerArea(QVBoxLayout* main)
    {
        pointerArea = new QWidget();
        auto* layout = new QVBoxLayout(pointerArea);
        layout->setContentsMargins(0, 6, 0, 0);
        layout->setSpacing(4);

        chainGrid = new QGridLayout();
        chainGrid->setSpacing(4);
        layout->addLayout(chainGrid);

        baseAddrEdit = new QLineEdit();
        baseAddrEdit->setMinimumWidth(100);

        baseExprLabel = new QLabel("-> ????????");
        baseExprLabel->setStyleSheet("color: #000000;");

        chainGrid->addWidget(baseAddrEdit, 9999, 1);
        chainGrid->addWidget(baseExprLabel, 9999, 3);

        auto* btnRow = new QHBoxLayout();
        addOffsetBtn = new QPushButton("Add Offset");
        removeOffsetBtn = new QPushButton("Remove Offset");

        btnRow->addWidget(addOffsetBtn);
        btnRow->addWidget(removeOffsetBtn);
        btnRow->addStretch();

        connect(addOffsetBtn, &QPushButton::clicked,
            this, &AddWatchDialog::onAddOffset);
        connect(removeOffsetBtn, &QPushButton::clicked,
            this, &AddWatchDialog::onRemoveOffset);

        layout->addLayout(btnRow);

        pointerArea->setVisible(false);
        main->addWidget(pointerArea);
    }
    void AddWatchDialog::buildButtons(QVBoxLayout* main)
    {
        auto* ok = new QPushButton("OK");
        auto* cancel = new QPushButton("Cancel");

        connect(ok, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancel, &QPushButton::clicked, this, &QDialog::reject);

        auto* row = new QHBoxLayout();
        row->addStretch();
        row->addWidget(ok);
        row->addWidget(cancel);

        main->addSpacing(8);
        main->addLayout(row);
    }
    void AddWatchDialog::addChainRow(int offset)
    {
        ChainRowUI row;
        int gridRow = chainRows.size();

        row.decBtn = new QPushButton("-");
        row.offsetEdit = new QLineEdit(QString("0x%1").arg(offset, 0, 16));
        row.incBtn = new QPushButton("+");
        row.exprLabel = new QLabel("-> ????????");

        chainGrid->addWidget(row.decBtn, gridRow, 0);
        chainGrid->addWidget(row.offsetEdit, gridRow, 1);
        chainGrid->addWidget(row.incBtn, gridRow, 2);
        chainGrid->addWidget(row.exprLabel, gridRow, 3);

        connect(row.decBtn, &QPushButton::clicked, this, [edit = row.offsetEdit] {
            bool ok = false;
            int val = edit->text().toInt(&ok, 16);
            if (ok) edit->setText(QString("0x%1").arg(val - 4, 0, 16));
            });

        connect(row.incBtn, &QPushButton::clicked, this, [edit = row.offsetEdit] {
            bool ok = false;
            int val = edit->text().toInt(&ok, 16);
            if (ok) edit->setText(QString("0x%1").arg(val + 4, 0, 16));
            });

        chainRows.push_back(row);
    }
    void AddWatchDialog::onPointerToggled(bool checked)
    {
        pointerArea->setVisible(checked);
    }

    void AddWatchDialog::onAddOffset()
    {
        // 默认添加一个 offset = 0x0
        addChainRow(0);
    }

    void AddWatchDialog::onRemoveOffset()
    {
        if (chainRows.isEmpty())
            return;

        // 删除最后一行
        int last = chainRows.size() - 1;
        auto& row = chainRows[last];

        // 从 grid 中移除控件
        chainGrid->removeWidget(row.decBtn);
        chainGrid->removeWidget(row.offsetEdit);
        chainGrid->removeWidget(row.incBtn);
        chainGrid->removeWidget(row.exprLabel);

        // 删除控件
        delete row.decBtn;
        delete row.offsetEdit;
        delete row.incBtn;
        delete row.exprLabel;

        chainRows.removeLast();
    }

    WatchInfo AddWatchDialog::result() const
    {
        WatchInfo info;

        info.description = descEdit->text();
        info.baseAddress = addrEdit->text();
        info.type = typeCombo->currentText();
        info.hex = hexCheck->isChecked();
        info.isSigned = signedCheck->isChecked();

        // pointer chain
        if (pointerCheck->isChecked()) {
            info.chain.clear();
            for (const auto& row : chainRows) {
                bool ok = false;
                uintptr_t off = row.offsetEdit->text().toULongLong(&ok, 16);
                if (ok)
                    info.chain.push_back(off);
            }
        }

        return info;
    }


} // namespace tracekit::gui
