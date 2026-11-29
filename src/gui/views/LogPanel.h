#pragma once
#include <QWidget>
#include <QTextEdit>
#include <QString>

namespace ecc::gui {

class LogPanel : public QWidget {
    Q_OBJECT
public:
    explicit LogPanel(QWidget* parent = nullptr);
    void appendLog(const QString& line);
    void appendValue(const QString& label, const QString& value);
    void appendTiming(const QString& label, double us);
};

} // namespace ecc::gui
