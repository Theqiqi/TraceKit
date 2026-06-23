#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

namespace tracekit::gui {

    /// Stub — will show hex dump of attached process memory
    class HexPage : public QWidget
    {
        Q_OBJECT
    public:
        explicit HexPage(QWidget* parent = nullptr)
            : QWidget(parent)
        {
            auto* layout = new QVBoxLayout(this);
            auto* label = new QLabel("Hex View — attach a process to begin", this);
            label->setAlignment(Qt::AlignCenter);
            layout->addWidget(label);
            setLayout(layout);
        }
    };

} // namespace tracekit::gui
