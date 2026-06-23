#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

namespace tracekit::gui {

    /// Stub — will show watch expressions for attached process
    class WatchPage : public QWidget
    {
        Q_OBJECT
    public:
        explicit WatchPage(QWidget* parent = nullptr)
            : QWidget(parent)
        {
            auto* layout = new QVBoxLayout(this);
            auto* label = new QLabel("Watch — attach a process to begin", this);
            label->setAlignment(Qt::AlignCenter);
            layout->addWidget(label);
            setLayout(layout);
        }
    };

} // namespace tracekit::gui
