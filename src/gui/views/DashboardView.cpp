#include "DashboardView.h"
#include <QVBoxLayout>
#include <QLabel>

namespace ecc::gui {

DashboardView::DashboardView(QWidget* parent) : QWidget(parent) {
    auto layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Dashboard", this));
}

} // namespace ecc::gui
