// DefensePanel.cpp
#include "gui/views/DefensePanel.h"
#include "core/defenses/Defender.h"
#include "core/defenses/ConstantTimeDefense.h"
#include "core/defenses/PointValidationDefense.h"
#include "core/defenses/DeterministicNonceDefense.h"
#include "core/defenses/StrongCurveDefense.h"
#include "core/curves/CurveFactory.h"
#include "core/protocols/ProtocolBase.h"
#include <QVBoxLayout>
#include <QCheckBox>

namespace ecc::gui {

DefensePanel::DefensePanel(QWidget* parent) : QWidget(parent) {
    auto layout = new QVBoxLayout(this);
    for (const char* name : {"ConstantTime", "PointValidation", "DeterministicNonce", "StrongCurve"}) {
        layout->addWidget(new QCheckBox(name, this));
    }
}

} // namespace ecc::gui