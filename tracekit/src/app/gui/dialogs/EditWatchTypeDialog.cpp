#include "EditWatchTypeDialog.h"
#include "../models/WatchModel.h"

namespace tracekit::gui {

    EditWatchTypeDialog::EditWatchTypeDialog(QWidget* parent)
        : QDialog(parent)
    {
        setWindowTitle(tr("Edit Watch Type"));
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        auto* main = new QVBoxLayout(this);
        main->setSizeConstraint(QLayout::SetFixedSize);

        // Row 1: Type combo
        typeCombo = new QComboBox(this);
        typeCombo->addItems({
            "1 Byte", "2 Bytes", "4 Bytes", "8 Bytes",
            "Float", "Double",
            "String",
            "Array of Byte"
        });
        main->addWidget(typeCombo);

        // Row 2: Hex + Signed
        hexCheck    = new QCheckBox(tr("Hexadecimal"), this);
        signedCheck = new QCheckBox(tr("Signed"), this);
        auto* rowFormat = new QHBoxLayout;
        rowFormat->addWidget(hexCheck);
        rowFormat->addWidget(signedCheck);
        rowFormat->addStretch();
        formatRowWidget = new QWidget(this);
        formatRowWidget->setLayout(rowFormat);
        main->addWidget(formatRowWidget);

        // Row 3: Length
        lengthSpin = new QSpinBox(this);
        lengthSpin->setRange(1, 4096);
        lengthSpin->setValue(32);
        auto* rowLength = new QHBoxLayout;
        rowLength->addWidget(new QLabel(tr("Length:"), this));
        rowLength->addWidget(lengthSpin);
        rowLength->addStretch();
        lengthRowWidget = new QWidget(this);
        lengthRowWidget->setLayout(rowLength);
        main->addWidget(lengthRowWidget);

        // Row 4: Encoding
        encodingCombo = new QComboBox(this);
        encodingCombo->addItems({ "UTF-8", "Unicode (UTF-16)", "ANSI" });
        auto* rowEncoding = new QHBoxLayout;
        rowEncoding->addWidget(new QLabel(tr("Encoding:"), this));
        rowEncoding->addWidget(encodingCombo);
        rowEncoding->addStretch();
        encodingRowWidget = new QWidget(this);
        encodingRowWidget->setLayout(rowEncoding);
        main->addWidget(encodingRowWidget);

        buildButtons(main);

        connect(typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &EditWatchTypeDialog::onTypeChanged);

        onTypeChanged(typeCombo->currentIndex());
    }

    void EditWatchTypeDialog::buildButtons(QVBoxLayout* main)
    {
        auto* ok = new QPushButton(tr("OK"), this);
        auto* cancel = new QPushButton(tr("Cancel"), this);

        connect(ok, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancel, &QPushButton::clicked, this, &QDialog::reject);

        auto* row = new QHBoxLayout();
        row->addStretch();
        row->addWidget(ok);
        row->addWidget(cancel);

        main->addSpacing(8);
        main->addLayout(row);
    }

    void EditWatchTypeDialog::onTypeChanged(int)
    {
        QString t = typeCombo->currentText();

        // Default: everything hidden and disabled
        formatRowWidget->setVisible(false);   // Hex + Signed
        lengthRowWidget->setVisible(false);   // Length
        encodingRowWidget->setVisible(false); // Encoding

        hexCheck->setEnabled(false);
        signedCheck->setEnabled(false);
        lengthSpin->setEnabled(false);
        encodingCombo->setEnabled(false);

        // ============================
        // Integer types (1/2/4/8 Bytes)
        // ============================
        if (t == "1 Byte" || t == "2 Bytes" ||
            t == "4 Bytes" || t == "8 Bytes")
        {
            formatRowWidget->setVisible(true);
            hexCheck->setEnabled(true);
            signedCheck->setEnabled(true);
            return;
        }

        // ============================
        // Float / Double
        // ============================
        if (t == "Float" || t == "Double")
        {
            formatRowWidget->setVisible(true);
            hexCheck->setEnabled(true);
            signedCheck->setChecked(false);
            signedCheck->setEnabled(false);
            return;
        }

        // ============================
        // String
        // ============================
        if (t == "String")
        {
            lengthRowWidget->setVisible(true);
            lengthSpin->setEnabled(true);

            encodingRowWidget->setVisible(true);
            encodingCombo->setEnabled(true);
            return;
        }

        // ============================
        // Array of Byte
        // ============================
        if (t == "Array of Byte")
        {
            lengthRowWidget->setVisible(true);
            lengthSpin->setEnabled(true);

            // Hex/Signed both disabled — Array is not an integer
            formatRowWidget->setVisible(false);
            return;
        }
    }

    void EditWatchTypeDialog::loadFrom(const WatchModel& m)
    {
        int idx = typeCombo->findText(m.type);
        if (idx >= 0)
            typeCombo->setCurrentIndex(idx);

        hexCheck->setChecked(m.hex);
        signedCheck->setChecked(m.isSigned);

        if (m.length > 0)
            lengthSpin->setValue(m.length);

        int encIdx = encodingCombo->findText(m.encoding);
        if (encIdx >= 0)
            encodingCombo->setCurrentIndex(encIdx);

        onTypeChanged(typeCombo->currentIndex());
    }

    void EditWatchTypeDialog::saveTo(QString& type, bool& hex, bool& isSigned,
                                     int& length, QString& encoding) const
    {
        type     = typeCombo->currentText();
        hex      = hexCheck->isChecked();
        isSigned = signedCheck->isChecked();
        length   = lengthRowWidget->isVisible() ? lengthSpin->value() : 0;
        encoding = encodingRowWidget->isVisible() ? encodingCombo->currentText()
                                                  : QString{};
    }

} // namespace tracekit::gui
