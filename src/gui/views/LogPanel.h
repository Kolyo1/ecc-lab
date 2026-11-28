#pragma once
#include <QWidget>
#include <QTextEdit>

namespace ecc::gui {

class LogPanel : public QWidget {
    Q_OBJECT
public:
    explicit LogPanel(QWidget* parent = nullptr);
    void appendLog(cosnt QString& line);
};

} // namespace ecc::gui
