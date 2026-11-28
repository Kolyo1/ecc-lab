
#include "gui/views/LogPanel.h"
#include <QVBoxLayout>
#include <QTextEdit>

namespace ecc::gui {

LogPanel::LogPanel(QWidget* parent) : QWidget(parent) {
    auto layout = new QVBoxLayout(this);
    auto text = new QTextEdit(this);
    text->setReadOnly(true);
    text->setStyleSheet("background: #1e1e1e; color: #d4d4d4; font-family: monospace;");
    layout->addWidget(text);
}

void LogPanel::appendLog(const QString& line) {
    for (auto child : findChildren<QTextEdit*>()) {
        child->append(line);
    }
}

} // namespace ecc::gui