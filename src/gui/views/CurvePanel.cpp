#include "CurvePanel.h"
#include "core/curves/CurveFactory.h"
#include "core/curves/CurveRegistry.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace ecc::gui {

    CurvePanel::CurvePanel(QWidget* parent) : QWidget(parent){
        auto layout = new QVBoxLayout(this);

        curveCombo_ = new QComboBox(this);
        CurveFactory::registerStandardCurves();
        for(const auto& name: CurveRegistry::instance().list()){
            curveCombo_->addItem(QString::fromStdString(name));
        }
        layout->addWidget(curveCombo_);

        paramsLabel_ = new QLabel("Select a curve", this);
        layout->addWidget(paramsLabel_);

        connect(curveCombo_, &QComboBox::currentTextChanged, this, [this](const QString& name){
            auto c = CurveFactory::create(name.toStdString());
            if(c){
                paramsLabel_->setText(QString::fromStdString(
                    "p = " + c->params().p.toString(16).substr(0, 16) + "...\n"
                    "a = " + c->params().a.toString(16).substr(0, 16) + "...\n"
                    "b = " + c->params().b.toString(16).substr(0, 16) + "...\n"));
            }

            });
        }
}


 // namespace ecc::gui
