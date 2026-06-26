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
        connect(addrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);
        connect(baseAddrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);

    }
    void AddWatchDialog::buildFormArea(QVBoxLayout* main)
    {
        auto* form = new QFormLayout();
        form->setLabelAlignment(Qt::AlignRight);

        buildAddressRow(form);
        buildDescriptionRow(form);
        buildValueRow(form);
        buildTypeRow(form);
        buildLengthRow(form);
        buildEncodingRow(form);

        connectTypeBehavior();

        main->addLayout(form);
    }
    void AddWatchDialog::buildAddressRow(QFormLayout* form)
    {
        addrEdit = new QLineEdit();
        addrEdit->setText("");
        addrEdit->setPlaceholderText("");
        form->addRow("Address:", addrEdit);
    }
    void AddWatchDialog::buildDescriptionRow(QFormLayout* form)
    {
        descEdit = new QLineEdit();
        descEdit->setText("No Description");
        form->addRow("Description:", descEdit);
    }
    void AddWatchDialog::buildValueRow(QFormLayout* form)
    {
        valueEdit = new QLineEdit();
        valueEdit->setPlaceholderText("???");
        valueEdit->setReadOnly(true);
        form->addRow("Value:", valueEdit);
    }
    void AddWatchDialog::buildTypeRow(QFormLayout* form)
    {
        typeCombo = new QComboBox();
        typeCombo->addItems({
            "4 Bytes", "1 Byte", "2 Bytes", "8 Bytes",
            "Float", "Double", "String", "Array of Byte"
            });
        typeCombo->setCurrentText("4 Bytes");

        form->addRow("Type:", typeCombo);
    }
    void AddWatchDialog::buildLengthRow(QFormLayout* form)
    {
        lengthLabel = new QLabel("Length:");
        arrayLengthEdit = new QLineEdit();
        arrayLengthEdit->setPlaceholderText("Length");

        lengthLabel->setVisible(false);
        arrayLengthEdit->setVisible(false);

        form->addRow(lengthLabel, arrayLengthEdit);
    }
    void AddWatchDialog::buildEncodingRow(QFormLayout* form)
    {
        stringEncodingRow = new QWidget();
        auto* encLayout = new QHBoxLayout(stringEncodingRow);
        encLayout->setContentsMargins(0, 0, 0, 0);

        auto* encLabel = new QLabel("Encoding:");
        stringEncodingCombo = new QComboBox();
        stringEncodingCombo->addItems({
            "Unicode (UTF-16)", "Codepage (ANSI)", "UTF-8"
            });

        encLayout->addWidget(encLabel);
        encLayout->addWidget(stringEncodingCombo);

        stringEncodingRow->setVisible(false);
        form->addRow(stringEncodingRow);
    }
    void AddWatchDialog::connectTypeBehavior()
    {
        connect(typeCombo, &QComboBox::currentTextChanged, this,
            [this](const QString& t)
            {
                bool isInt =
                    t.contains("1 Byte") ||
                    t.contains("2 Bytes") ||
                    t.contains("4 Bytes") ||
                    t.contains("8 Bytes");

                bool isFloat =
                    t.contains("Float") ||
                    t.contains("Double");

                bool isAob =
                    t.contains("Array of Byte", Qt::CaseInsensitive);

                bool isStr =
                    t.contains("String", Qt::CaseInsensitive);

                // Length 行
                lengthLabel->setVisible(isAob || isStr);
                arrayLengthEdit->setVisible(isAob || isStr);

                // Encoding 行
                stringEncodingRow->setVisible(isStr);

                // Signed 控制
                if (isInt) {
                    signedCheck->setEnabled(true);
                }
                else {
                    signedCheck->setChecked(false);
                    signedCheck->setEnabled(false);
                }

                // Hex 控制
                if (isStr) {
                    hexCheck->setChecked(false);
                    hexCheck->setEnabled(false);
                }
                else {
                    hexCheck->setEnabled(true);
                }
            });
        connect(typeCombo, &QComboBox::currentTextChanged,
            this, &AddWatchDialog::updatePointerPreview);

    }

    void AddWatchDialog::buildCheckRow(QVBoxLayout* main)
    {
        auto* row = new QHBoxLayout();
        row->setContentsMargins(0, 4, 0, 4);
        row->setSpacing(15);

        pointerCheck = new QCheckBox("Pointer");
        hexCheck = new QCheckBox("Hexadecimal");
        hexCheck->setChecked(false);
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

        // 关键：收紧 + / - 按钮宽度
        row.decBtn->setFixedWidth(22);
        row.incBtn->setFixedWidth(22);
        row.decBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        row.incBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        chainGrid->addWidget(row.decBtn, gridRow, 0);
        chainGrid->addWidget(row.offsetEdit, gridRow, 1);
        chainGrid->addWidget(row.incBtn, gridRow, 2);
        chainGrid->addWidget(row.exprLabel, gridRow, 3);

        // 下面是你原来的连接逻辑，保持不变（如果你已经按类型步长改过，就用新的）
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
        connect(row.offsetEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);


    }

    void AddWatchDialog::onPointerToggled(bool checked)
    {
        // 只隐藏内容，不隐藏 pointerArea 本身
        pointerArea->setVisible(true);

        for (auto& row : chainRows) {
            row.decBtn->setHidden(!checked);
            row.offsetEdit->setHidden(!checked);
            row.incBtn->setHidden(!checked);
            row.exprLabel->setHidden(!checked);
        }

        baseAddrEdit->setHidden(!checked);
        baseExprLabel->setHidden(!checked);
        addOffsetBtn->setHidden(!checked);
        removeOffsetBtn->setHidden(!checked);

        // Keep addrEdit readOnly when pointer mode is active (display-only)
        addrEdit->setReadOnly(checked);

        updatePointerPreview();

    }

    void AddWatchDialog::onAddOffset()
    {
        // 默认添加一个 offset = 0x0
        addChainRow(0);
        updatePointerPreview();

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
        updatePointerPreview();

    }

    WatchInfo AddWatchDialog::result() const
    {
        WatchInfo info;

        // --- Description ---
        // If user cleared the edit box, store "No Description" instead of empty.
        // This prevents downstream fallback to baseAddress (a common bug).
        {
            QString desc = descEdit->text().trimmed();
            info.description = desc.isEmpty() ? QStringLiteral("No Description") : desc;
        }

        // --- Address ---
        info.baseAddress = addrEdit->text();
        info.type = typeCombo->currentText();
        info.hex = hexCheck->isChecked();
        info.isSigned = signedCheck->isChecked();

        // --- String / AOB 扩展字段 ---
        if (lengthLabel->isVisible()) {
            info.length = arrayLengthEdit->text().toInt();
        }
        else {
            info.length = 0; // 使用默认长度
        }

        if (stringEncodingRow->isVisible()) {
            info.encoding = stringEncodingCombo->currentText();
        }
        else {
            info.encoding.clear();
        }

        // --- Pointer chain ---
        if (pointerCheck->isChecked()) {
            info.chain.clear();

            // base address override（pointer 模式下使用 baseAddrEdit）
            info.baseAddress = baseAddrEdit->text();

            for (const auto& row : chainRows) {
                bool ok = false;
                uintptr_t off = row.offsetEdit->text().toULongLong(&ok, 16);
                if (ok)
                    info.chain.push_back(off);
            }
        }

        return info;
    }
    void AddWatchDialog::loadFrom(const WatchModel& m)
    {
        // --- Description ---
        if (m.description.isEmpty())
            descEdit->setText("No Description");
        else
            descEdit->setText(m.description);

        // --- Type ---
        int typeIdx = typeCombo->findText(m.type);
        if (typeIdx >= 0) typeCombo->setCurrentIndex(typeIdx);

        // --- Hex / Signed ---
        hexCheck->setChecked(m.hex);
        signedCheck->setChecked(m.isSigned);

        // --- Length (QLineEdit, not spin) ---
        if (m.length > 0)
            arrayLengthEdit->setText(QString::number(m.length));

        // --- Encoding ---
        int encIdx = stringEncodingCombo->findText(m.encoding);
        if (encIdx >= 0) stringEncodingCombo->setCurrentIndex(encIdx);

        // --- Pointer chain ---
        if (!m.chain.empty()) {
            // Pointer mode: addrEdit shows resolved address (display-only),
            // baseAddrEdit shows base address (disabled)

            addrEdit->setText(QString("0x%1").arg(m.resolvedAddr, 0, 16).toUpper());
            addrEdit->setReadOnly(true);

            baseAddrEdit->setText(QString("0x%1").arg(m.baseAddr, 0, 16).toUpper());
            baseAddrEdit->setEnabled(false);

            // Clear existing chain rows
            while (!chainRows.isEmpty()) {
                int last = chainRows.size() - 1;
                auto& row = chainRows[last];
                chainGrid->removeWidget(row.decBtn);
                chainGrid->removeWidget(row.offsetEdit);
                chainGrid->removeWidget(row.incBtn);
                chainGrid->removeWidget(row.exprLabel);
                delete row.decBtn;
                delete row.offsetEdit;
                delete row.incBtn;
                delete row.exprLabel;
                chainRows.removeLast();
            }

            // Populate chain from model BEFORE enabling pointer mode
            for (auto off : m.chain)
                addChainRow(static_cast<int>(off));

            // Enable pointer mode (triggers onPointerToggled with populated rows)
            pointerCheck->setChecked(true);
        }
        else {
            // Plain address mode: addrEdit shows base address (editable)
            pointerCheck->setChecked(false);

            if (m.baseAddr == 0)
                addrEdit->setText("");
            else
                addrEdit->setText(QString("0x%1").arg(m.baseAddr, 0, 16).toUpper());

            addrEdit->setReadOnly(false);
        }

        updatePointerPreview();
        updateValuePreview();
    }

    void AddWatchDialog::updatePointerPreview()
    {
        if (!pointerCheck || !pointerCheck->isChecked())
            return;
        if (!m_vm || !m_vm->session())
            return;

        auto& session = *m_vm->session();
        auto& mem = session.Ctx().Memory();

        PointerComponent comp;
        comp.base = baseAddrEdit->text().toULongLong(nullptr, 16);

        comp.offsets.clear();
        for (const auto& row : chainRows) {
            bool ok = false;
            int off = row.offsetEdit->text().toInt(&ok, 16);
            if (ok)
                comp.offsets.push_back(off);
        }

        // 解析链
        if (!session.Pointer().Resolve(comp)) {
            baseExprLabel->setText("-> <invalid>");
            for (auto& row : chainRows)
                row.exprLabel->setText("-> <invalid>");
            valueEdit->setText("??");
            return;
        }

        // 显示每一层
        uintptr_t addr = comp.base;
        baseExprLabel->setText(QString("-> 0x%1").arg(addr, 0, 16).toUpper());

        for (int i = 0; i < chainRows.size(); ++i) {
            uintptr_t next = 0;
            mem.Read(addr + comp.offsets[i], next);
            addr = next;
            chainRows[i].exprLabel->setText(QString("-> 0x%1").arg(addr, 0, 16).toUpper());
        }

        updateValuePreview();
    }

    void AddWatchDialog::updateValuePreview()
    {
        if (!pointerCheck || !pointerCheck->isChecked())
            return;
        if (!m_vm || !m_vm->session())
            return;

        auto& session = *m_vm->session();
        auto& mem = session.Ctx().Memory();

        // 重新解析链
        PointerComponent comp;
        comp.base = baseAddrEdit->text().toULongLong(nullptr, 16);

        for (const auto& row : chainRows) {
            bool ok = false;
            int off = row.offsetEdit->text().toInt(&ok, 16);
            if (ok)
                comp.offsets.push_back(off);
        }

        if (!session.Pointer().Resolve(comp)) {
            valueEdit->setText("??");
            return;
        }

        uintptr_t addr = comp.result;
        QString type = typeCombo->currentText();

        // -----------------------------------------
        // String（UTF‑8 预览）
        // -----------------------------------------
        if (type == "String") {
            char buf[65] = {};
            for (int i = 0; i < 64; ++i) {
                uint8_t ch = 0;
                if (!mem.Read(addr + i, ch) || ch == 0)
                    break;
                buf[i] = (char)ch;
            }
            valueEdit->setText(QString::fromUtf8(buf));
            return;
        }

        // -----------------------------------------
        // Array of Byte（使用 ReadRaw）
        // -----------------------------------------
        if (type == "Array of Byte") {
            uint8_t bytes[8] = {};
            mem.ReadRaw(addr, bytes, 8);   // ⭐ 正确用法

            QString s;
            for (int i = 0; i < 8; ++i)
                s += QString("%1 ").arg(bytes[i], 2, 16, QLatin1Char('0'));

            valueEdit->setText(s.trimmed().toUpper());
            return;
        }

        // -----------------------------------------
        // Numeric
        // -----------------------------------------
        uint64_t raw = 0;
        if (!mem.Read(addr, raw)) {
            valueEdit->setText("??");
            return;
        }

        if (type == "Float") {
            float f;
            uint32_t lo = (uint32_t)raw;
            memcpy(&f, &lo, sizeof(f));
            valueEdit->setText(QString::number(f));
            return;
        }

        if (type == "Double") {
            double d;
            memcpy(&d, &raw, sizeof(d));
            valueEdit->setText(QString::number(d));
            return;
        }

        valueEdit->setText(QString::number(raw));
    }



} // namespace tracekit::gui
