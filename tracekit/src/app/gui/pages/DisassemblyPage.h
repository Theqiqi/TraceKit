#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

namespace tracekit::gui {

    /// Stub — will show disassembly view of attached process
    class DisassemblyPage : public QWidget
    {
        Q_OBJECT
    public:
        explicit DisassemblyPage(QWidget* parent = nullptr)
            : QWidget(parent)
        {
            auto* layout = new QVBoxLayout(this);
            auto* label = new QLabel("Disassembly — attach a process to begin", this);
            label->setAlignment(Qt::AlignCenter);
            layout->addWidget(label);
            setLayout(layout);
        }
    };

} // namespace tracekit::gui
