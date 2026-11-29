#include "gui/views/MainWindow.h"
#include "gui/controllers/DemoController.h"
#include "gui/views/CurvePanel.h"
#include "gui/views/KeyPanel.h"
#include "gui/views/AttackPanel.h"
#include "gui/views/DefensePanel.h"
#include "gui/views/LogPanel.h"
#include <QTabWidget>

namespace ecc::gui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    tabs_ = new QTabWidget(this);
    setCentralWidget(tabs_);

    controller_ = new DemoController(this);

    tabs_->addTab(new CurvePanel(this), "Curves");
    tabs_->addTab(new KeyPanel(this), "Keys");
    tabs_->addTab(new AttackPanel(this), "Attacks");
    tabs_->addTab(new DefensePanel(controller_, this), "Defenses");
    tabs_->addTab(new LogPanel(this), "Log");

    setWindowTitle("ECC Lab");
    resize(900, 600);
}

} // namespace ecc::gui
