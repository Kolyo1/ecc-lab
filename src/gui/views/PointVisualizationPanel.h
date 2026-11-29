#pragma once
#include <QWidget>

namespace ecc::gui {

class PointVisualizationPanel : public QWidget {
    Q_OBJECT
public:
    explicit PointVisualizationPanel(QWidget* parent = nullptr);
protected:
    void paintEvent(QPaintEvent* event) override;
};

} // namespace ecc::gui
