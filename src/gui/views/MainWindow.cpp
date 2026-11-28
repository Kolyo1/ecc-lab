#include "MainWindow.h"
#include "DemoController.h"
#include "WorkerThread.h"
#include "CurvePanel.h"
#include "KeyPanel.h"
#include "AttackPanel.h"
#include "DefensePanel.h"
#include "LogPanel.h"
#include <QTabWidget>

namespace ecc::gui {

    MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent){
        auto tabs = new QTabWidget(this);
        setCentralWidget(tabs);

        auto controller = new DemoController(this);

        tabs->addTab(new CurvePanel(this), "Curves");
        tabs->addTab(new KeyPanel(this), "Keys");
        tabs->addTab(new AttackPanel(this), "Attacks");
        tabs->addTab(new DefensePanel(this), "Defenses");
        tabs->addTab(new LogPanel(this), "Log");

        setWindowTitle("ECC Lab");
        resize(900, 600);
    }
} // namespace ecc::gui
