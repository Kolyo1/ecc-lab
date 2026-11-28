#pragma once
#include <QMainWindow>
#include <QTabWidget>

namespace ecc::gui {

class DemoController;
class CurvePanel;
class KeyPanel;
class AttackPanel;
class DefensePanel;
class LogPanel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
private:
    QTabWidget* tabs_;
    DemoController* controller_;
};

} // namespace ecc::gui
