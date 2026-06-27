#include "AddWatchDialog.h"
#include <QTimer>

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
                    t.contains("Float") || t.contains("Double");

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

                // ✅ 强制刷新布局并调整对话框大小，防止控件重叠
                pointerArea->adjustSize();
                adjustSize();
                update();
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
        connect(hexCheck, &QCheckBox::toggled, this, [this]() {
            if (pointerCheck->isChecked())
                updatePointerPreview();
            else
                updateValuePreview();
        });
        connect(signedCheck, &QCheckBox::toggled, this, [this]() {
            if (pointerCheck->isChecked())
                updatePointerPreview();
            else
                updateValuePreview();
        });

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

        pointerArea->setVisible(true);
        pointerArea->setFixedHeight(0);   // 初始折叠，等 pointerCheck 勾选时展开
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
    void AddWatchDialog::refreshGridPositions()
    {
        // CE 倒序显示：chainRows[N-1]（最后 offset/顶层）在最上面，chainRows[0] 在下面
        for (int i = 0; i < chainRows.size(); ++i) {
            auto& r = chainRows[i];
            int gridRow = chainRows.size() - i;  // 倒序：i=0 → gridRow=N, i=N-1 → gridRow=1
            chainGrid->addWidget(r.decBtn, gridRow, 0);
            chainGrid->addWidget(r.offsetEdit, gridRow, 1);
            chainGrid->addWidget(r.incBtn, gridRow, 2);
            chainGrid->addWidget(r.exprLabel, gridRow, 3);
        }
    }

    void AddWatchDialog::addChainRow(int offset)
    {
        ChainRowUI row;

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

        // 先 push 到 vector，再刷新所有 grid 位置（倒序）
        chainRows.push_back(row);
        refreshGridPositions();

        // +/- 按钮：改 offset 后手动 emit textChanged，避免 setText 不触发信号
        connect(row.decBtn, &QPushButton::clicked, this, [this, edit = row.offsetEdit] {
            bool ok = false;
            int val = edit->text().toInt(&ok, 16);
            if (!ok) val = 0;
            val -= 4;
            edit->setText(QString("0x%1").arg(val, 0, 16));
            emit edit->textChanged(edit->text());
            });

        connect(row.incBtn, &QPushButton::clicked, this, [this, edit = row.offsetEdit] {
            bool ok = false;
            int val = edit->text().toInt(&ok, 16);
            if (!ok) val = 0;
            val += 4;
            edit->setText(QString("0x%1").arg(val, 0, 16));
            emit edit->textChanged(edit->text());
            });

        connect(row.offsetEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updatePointerPreview);
        connect(row.offsetEdit, &QLineEdit::textChanged, this, &AddWatchDialog::updateValuePreview);
    }

    void AddWatchDialog::onPointerToggled(bool checked)
    {
        // 始终保持 pointerArea 可见，通过高度控制来收缩/展开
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

        // ⭐ 指针模式：addrEdit 只读但允许选中和复制
        addrEdit->setFocusPolicy(Qt::StrongFocus);
        addrEdit->setCursor(Qt::IBeamCursor);
        addrEdit->setStyleSheet("");
        addrEdit->setReadOnly(checked);

        // ✅ 高度控制：勾选时恢复自动高度，取消时强制高度为 0
        if (checked) {
            pointerArea->setMinimumHeight(0);
            pointerArea->setMaximumHeight(QWIDGETSIZE_MAX);
        } else {
            pointerArea->setFixedHeight(0);
        }

        if (checked) {
            // ⭐ 如果没有偏移行，自动加一行（留空，等待用户输入）
            if (chainRows.isEmpty())
                addChainRow(0);
        }
        else {
            // 将 baseAddrEdit 的值同步回 addrEdit
            if (!baseAddrEdit->text().isEmpty())
                addrEdit->setText(baseAddrEdit->text());
        }

        // 立即调整对话框大小
        adjustSize();
        update();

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
        // 如果只剩最后一行，取消指针模式（退出指针链编辑）
        if (chainRows.size() <= 1) {
            pointerCheck->setChecked(false);   // 触发 onPointerToggled(false) 清理
            return;
        }

        // 正常删除最顶层的一行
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
        refreshGridPositions();
        updatePointerPreview();

        // ✅ 强制 pointerArea 重新计算内部布局
        pointerArea->adjustSize();
        // ✅ 立即调整整个对话框大小
        adjustSize();
        update();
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
                uintptr_t off = WatchViewModel::parseHexAddr(row.offsetEdit->text(), &ok);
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
            addrEdit->setFocusPolicy(Qt::StrongFocus);
            addrEdit->setCursor(Qt::IBeamCursor);
            addrEdit->setStyleSheet("");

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

    // ============================================================
    // View: collect UI offsets → pure data extraction
    // ============================================================

    std::vector<uintptr_t> AddWatchDialog::collectOffsets() const
    {
        std::vector<uintptr_t> offsets;
        for (const auto& row : chainRows) {
            bool ok = false;
            uintptr_t off = WatchViewModel::parseHexAddr(row.offsetEdit->text(), &ok);
            if (ok) offsets.push_back(off);
        }
        return offsets;
    }

    // ============================================================
    // View: static hex formatting helper
    // ============================================================

    QString AddWatchDialog::hex(uintptr_t v)
    {
        return QStringLiteral("0x") + QString::number(v, 16).toUpper();
    }

    // ============================================================
    // View: coordinate ViewModel calls + render results
    // ============================================================

    void AddWatchDialog::updatePointerPreview()
    {
        if (!pointerCheck || !pointerCheck->isChecked())
            return;
        if (!m_vm)
            return;

        // 解析基址
        bool okBase = false;
        uintptr_t base = WatchViewModel::parseHexAddr(baseAddrEdit->text(), &okBase);
        if (!okBase) {
            baseExprLabel->setText("-> ????????");
            addrEdit->setText("????????");
            valueEdit->setText("????????");
            return;
        }

        // ⭐ 单独读取 base 解引用值，作为基址行显示的内容
        bool baseOk = false;
        uintptr_t baseDeref = m_vm->readPointerValue(base, &baseOk);
        if (!baseOk) {
            baseExprLabel->setText("-> ????????");
            addrEdit->setText("????????");
            valueEdit->setText("????????");
            return;
        }
        baseExprLabel->setText("-> " + hex(baseDeref));  // 正确的第一级地址

        // 收集偏移并计算步骤链（结果已反转，steps[0] 为最顶层偏移）
        auto offsets = collectOffsets();
        PointerChainViewModel chainVM;
        auto steps = chainVM.compute(base, offsets, m_vm);        if (!steps.empty()) {
            const auto& last = steps[0];
            bool inputValid = last.ok || last.input != 0;  // 自身失败但 input 有效
            addrEdit->setText(inputValid ? hex(last.physical) : "????????");
            if (inputValid) {
                valueEdit->setText(m_vm->computeValue(
                    last.physical,
                    typeCombo->currentText(),
                    hexCheck->isChecked(),
                    signedCheck->isChecked(),
                    arrayLengthEdit->text().toInt(),
                    stringEncodingCombo->currentText()
                ));
            } else {
                valueEdit->setText("????????");
            }
        } else {
            addrEdit->setText("????????");
            valueEdit->setText("????????");
        }

        // 渲染各偏移行的表达式
        renderStepsToUI(steps);
    }

    // ============================================================
    // View: pure rendering — no calculation, no memory read
    // ============================================================
    void AddWatchDialog::renderStepsToUI(const std::vector<PointerStep>& steps)
    {
        int rowCount = chainRows.size();
        int stepCount = static_cast<int>(steps.size());

        for (int ui = 0; ui < rowCount; ++ui)
        {
            int rowIndex = rowCount - 1 - ui;
            auto& row = chainRows[rowIndex];

            bool hasStep = (ui < stepCount);
            const PointerStep& s = hasStep ? steps[ui] : PointerStep{};

            // 区分"自身失败"（input 有效）vs "继承失败"（input 被置零）
            bool showAddr = hasStep && (s.ok || (s.input != 0));

            QString in  = showAddr ? hex(s.input)    : "????????";
            QString off = row.offsetEdit->text().trimmed().isEmpty()
                ? "?" : hex(s.offset);
            QString phy = showAddr ? hex(s.physical) : "????????";

            if (ui == 0) {
                // 顶层（最后一级偏移）：input + offset = physical
                row.exprLabel->setText(
                    QString("%1 + %2 = %3").arg(in).arg(off).arg(phy));
            }
            else {
                // 下层（非最终偏移）：-> [input + offset] -> deref
                QString drf = (hasStep && s.ok) ? hex(s.deref) : "????????";
                row.exprLabel->setText(
                    QString("->[%1 + %2] -> %3").arg(in).arg(off).arg(drf));
            }
        }
    }

    // ============================================================
    // View: delegate value computation to ViewModel
    // ============================================================

    void AddWatchDialog::updateValuePreview()
    {
        if (!m_vm) {
            valueEdit->setText("??");
            return;
        }

        // ✅ 指针模式下，值显示由 updatePointerPreview 全权负责
        if (pointerCheck->isChecked()) {
            updatePointerPreview();
            return;
        }

        // Delegate to ViewModel — pure computation, no memory read in View
        uintptr_t baseAddr = WatchViewModel::parseHexAddr(addrEdit->text(), nullptr);

        valueEdit->setText(
            m_vm->computeValue(
                baseAddr,
                typeCombo->currentText(),
                hexCheck->isChecked(),
                signedCheck->isChecked(),
                arrayLengthEdit->text().toInt(),
                stringEncodingCombo->currentText()
            )
        );
    }

} // namespace tracekit::gui
