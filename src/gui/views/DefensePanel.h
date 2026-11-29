#pragma once
#include <QWidget>
#include <QCheckBox>
#include <QVector>

namespace ecc::gui {

class DemoController;

class DefensePanel : public QWidget {
    Q_OBJECT
public:
    explicit DefensePanel(DemoController* controller, QWidget* parent = nullptr);
private:
    DemoController* controller_;
    QVector<QCheckBox*> checkboxes_;
};

} // namespace ecc::gui
