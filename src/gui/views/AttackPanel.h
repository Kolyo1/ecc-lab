#pragma once
#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>

namespace ecc::gui {

class AttackPanel : public QWidget {
    Q_OBJECT
public:
    explicit AttackPanel(QWidget* parent = nullptr);
private:
    QComboBox* attackCombo_;
    QPushButton* runButton_;
    QLabel* resultLabel_;
    QTextEdit* stepsText_;
};

} // namespace ecc::gui
