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

void LogPanel::appendValue(const QString& label, const QString& value) {
    appendLog(QString("<span style='color:#4ec9b0;'>[INFO]</span> %1 = %2")
        .arg(label, value));
}

void LogPanel::appendTiming(const QString& label, double us) {
    appendLog(QString("<span style='color:#dcdcaa;'>[TIMING]</span> %1: %2 us")
        .arg(label).arg(us));
}

} // namespace ecc::gui
