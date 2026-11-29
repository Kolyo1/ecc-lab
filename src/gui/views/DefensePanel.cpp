#include "gui/views/DefensePanel.h"
#include "gui/controllers/DemoController.h"
#include <QVBoxLayout>
#include <QCheckBox>

namespace ecc::gui {

DefensePanel::DefensePanel(DemoController* controller, QWidget* parent)
    : QWidget(parent), controller_(controller) {
    auto layout = new QVBoxLayout(this);

    for (const char* name : {"ConstantTime", "PointValidation", "DeterministicNonce", "StrongCurve"}) {
        auto cb = new QCheckBox(name, this);
        checkboxes_.push_back(cb);
        layout->addWidget(cb);

        connect(cb, &QCheckBox::toggled, this, [this, name](bool on) {
            if (controller_) controller_->toggleDefense(QString::fromLatin1(name), on);
        });
    }
}

} // namespace ecc::gui
