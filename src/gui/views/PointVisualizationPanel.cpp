#include "gui/views/PointVisualizationPanel.h"
#include <QPainter>
#include <QPaintEvent>

namespace ecc::gui {

PointVisualizationPanel::PointVisualizationPanel(QWidget* parent) : QWidget(parent) {
    setMinimumSize(300, 300);
}

void PointVisualizationPanel::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int cx = width() / 2, cy = height() / 2;
    painter.drawLine(0, cy, width(), cy);
    painter.drawLine(cx, 0, cx, height());

    auto toScreen = [&](int x, int y) {
        return QPoint(cx + x * 20, cy - y * 20);
    };

    painter.setBrush(Qt::red);
    painter.drawEllipse(toScreen(5, 1), 5, 5);
    painter.drawEllipse(toScreen(6, 3), 5, 5);
    painter.drawText(toScreen(5, 1) + QPoint(8, -8), "(5,1)");
    painter.drawText(toScreen(6, 3) + QPoint(8, -8), "(6,3)");
}

} // namespace ecc::gui
