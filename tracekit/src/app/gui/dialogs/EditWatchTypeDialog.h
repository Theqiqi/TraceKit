#pragma once
#include <QDialog>
#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

namespace tracekit::gui {

    struct WatchModel;

    class EditWatchTypeDialog : public QDialog {
        Q_OBJECT
    public:
        explicit EditWatchTypeDialog(QWidget* parent = nullptr);

        void loadFrom(const WatchModel& m);
        void saveTo(QString& type, bool& hex, bool& isSigned,
                    int& length, QString& encoding) const;

    private slots:
        void onTypeChanged(int index);

    private:
        void buildButtons(QVBoxLayout* main);

        QComboBox* typeCombo;
        QCheckBox* hexCheck;
        QCheckBox* signedCheck;
        QSpinBox* lengthSpin;
        QComboBox* encodingCombo;

        QWidget* formatRowWidget  = nullptr; // Hex + Signed
        QWidget* lengthRowWidget  = nullptr; // Length
        QWidget* encodingRowWidget = nullptr; // Encoding
    };

} // namespace tracekit::gui
