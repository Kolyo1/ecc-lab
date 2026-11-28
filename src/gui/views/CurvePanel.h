#pragma once
#include <QWidget>
#include <QComboBox>
#include <QLabel>

namespace ecc::gui {

class CurvePanel : public QWidget {
    Q_OBJECT
public:
    explicit CurvePanel(QWidget* parent = nullptr);
private:
    QComboBox* curveCombo_;
    QLabel* paramsLabel_;
};

} // namespace ecc::gui
