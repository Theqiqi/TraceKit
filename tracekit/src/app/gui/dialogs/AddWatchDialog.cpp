#include "AddWatchDialog.h"

namespace tracekit::gui {

    AddWatchDialog::AddWatchDialog(QWidget* parent)
        : QDialog(parent)
        , m_vm(nullptr)
    {
        setWindowTitle("Add Watch");

        auto* main = new QVBoxLayout(this);
        main->setSizeConstraint(QLayout::SetMinAndMaxSize);

        buildFormArea(main);
        buildCheckRow(main);
        buildPointerArea(main);
        buildButtons(main);
        connect(addrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);
        connect(addrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updateValuePreview);
        connect(baseAddrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);
        connect(baseAddrEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updateValuePreview);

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
        connect(arrayLengthEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updateValuePreview);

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
        connect(stringEncodingCombo, &QComboBox::currentTextChanged, this, &AddWatchDialog::updateValuePreview);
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
        connect(typeCombo, &QComboBox::currentTextChanged,
            this, &AddWatchDialog::updateValuePreview);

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
        connect(hexCheck, &QCheckBox::toggled,
            this, &AddWatchDialog::updateValuePreview);
        connect(signedCheck, &QCheckBox::toggled,
            this, &AddWatchDialog::updateValuePreview);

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
        row.offsetEdit = new QLineEdit(
            offset < 0 ? "" : QString("0x%1").arg(offset, 0, 16));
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
        connect(row.offsetEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updateValuePreview);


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

        // 核心修复：勾选指针时禁用 addrEdit，取消勾选时恢复
        addrEdit->setDisabled(checked);

        if (checked) {
            // ⚠️ 不同步 addrEdit → baseAddrEdit：addrEdit 在 pointer 模式下是最终地址，不是基址

            // ⭐ 如果没有偏移行，自动加一行（留空，等待用户输入）
            if (chainRows.isEmpty())
                addChainRow(-1);
        }
        else {
            // 取消勾选指针时：恢复 addrEdit 的可编辑性
            addrEdit->setReadOnly(false);

            // 将 baseAddrEdit 的值同步回 addrEdit
            if (!baseAddrEdit->text().isEmpty())
                addrEdit->setText(baseAddrEdit->text());
        }

        updatePointerPreview();
        updateValuePreview();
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
        // baseAddress is set below in the pointer/non-pointer branch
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

            // ⭐ pointer 模式下：基址来自 baseAddrEdit，而不是 addrEdit
            info.baseAddress = baseAddrEdit->text();

            for (const auto& row : chainRows) {
                bool ok = false;
                uintptr_t off = row.offsetEdit->text().toULongLong(&ok, 16);
                if (ok)
                    info.chain.push_back(off);
            }
        }
        else {
            // 非 pointer 模式：基址来自 addrEdit
            info.baseAddress = addrEdit->text();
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

            addrEdit->setText(QStringLiteral("0x") + QString::number(m.resolvedAddr, 16).toUpper());
            addrEdit->setReadOnly(true);

            baseAddrEdit->setText(m.baseAddress);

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
                addrEdit->setText(QStringLiteral("0x") + QString::number(m.baseAddr, 16).toUpper());

            addrEdit->setReadOnly(false);
        }

        updatePointerPreview();
        updateValuePreview();
    }

    // --- Helper: parse hex address string, stripping optional "0x" prefix ---
    static uintptr_t parseHexAddr(const QString& s, bool* ok)
    {
        QString trimmed = s.trimmed();
        if (trimmed.startsWith(QStringLiteral("0x"), Qt::CaseInsensitive))
            trimmed = trimmed.mid(2);
        return trimmed.toULongLong(ok, 16);
    }

    void AddWatchDialog::updatePointerPreview()
    {
        if (!pointerCheck || !pointerCheck->isChecked())
            return;

        bool okBase = false;
        uintptr_t base = parseHexAddr(baseAddrEdit->text(), &okBase);

        // Module base display (from ViewModel, not direct session access)
        QString modBaseStr = QStringLiteral("????????");
        if (m_vm) {
            uintptr_t modBase = m_vm->getModuleBase();
            if (modBase != 0)
                modBaseStr = QString::number(modBase, 16).toUpper();
        }

        QString baseStr = okBase
            ? QString::number(base, 16).toUpper()
            : QStringLiteral("????????");

        baseExprLabel->setText(modBaseStr + QStringLiteral(" | ->") + baseStr);

        // Address calculator mode: each row = previous + offset (no memory read)
        uintptr_t current = base;
        bool chainBroken = !okBase;

        for (int i = 0; i < chainRows.size(); ++i)
        {
            auto& row = chainRows[i];

            bool okOff = false;
            uintptr_t off = parseHexAddr(row.offsetEdit->text(), &okOff);

            if (chainBroken) {
                row.exprLabel->setText(QStringLiteral("???????? + ???????? = ????????"));
                continue;
            }

            if (!okOff) {
                row.exprLabel->setText(
                    QString::number(current, 16).toUpper() +
                    QStringLiteral(" + ? = ????????"));
                chainBroken = true;
                continue;
            }

            uintptr_t result = current + off;

            row.exprLabel->setText(
                QString::number(current, 16).toUpper() +
                QStringLiteral(" + ") +
                QString::number(off, 16).toUpper() +
                QStringLiteral(" = ") +
                QString::number(result, 16).toUpper()
            );

            current = result;
        }

        // Final address display on addrEdit
        addrEdit->setText(
            chainBroken && !okBase
            ? QStringLiteral("????????")
            : QString::number(current, 16).toUpper()
        );
    }

    void AddWatchDialog::updateValuePreview()
    {
        if (!m_vm) {
            valueEdit->setText(QStringLiteral("??"));
            return;
        }

        WatchModel temp;

        // 非 pointer 模式
        if (!pointerCheck->isChecked()) {
            temp.baseAddr = parseHexAddr(addrEdit->text(), nullptr);
        }
        else {
            temp.baseAddr = parseHexAddr(baseAddrEdit->text(), nullptr);

            temp.chain.clear();
            for (const auto& row : chainRows) {
                bool ok = false;
                uintptr_t off = parseHexAddr(row.offsetEdit->text(), &ok);
                if (ok) temp.chain.push_back(off);
            }
        }

        temp.type = typeCombo->currentText();
        temp.hex = hexCheck->isChecked();
        temp.isSigned = signedCheck->isChecked();
        temp.length = arrayLengthEdit->text().toInt();
        temp.encoding = stringEncodingCombo->currentText();

        // Delegate all business logic to ViewModel
        m_vm->evaluateItem(temp);

        valueEdit->setText(temp.value);
    }




} // namespace tracekit::gui
