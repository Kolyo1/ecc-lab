#include "KeyPanel.h"
#include "core/curves/CurveFactory.h"
#include "core/strategies/DoubleAndAdd.h"
#include "core/protocols/ECDSA.h"
#include <QVBoxLayout>

namespace ecc::gui {

    KeyPanel::KeyPanel(QWidget* parent) QWidget(parent){
        auto layout = new QVBoxLayout(this);

        genButton_ = new QPushButton("Generate Key Pair", this);
        layout->addWidget(genButton_);

        output = new QTextEdit(this);
        output->setReadOnly(true);
        layout->addWidget(output_);

        connect(genButton_, &QPushButton::clicked, this, [this](){
            autp curve = CurveFactory::create("secp256k1");
            std::shared_ptr<ICurve> sc(curve.release());
            auto proto = std::make_shared<ECDSA>(sc, std::make_shared<DoubleAndAdd>());
            proto->generateKeys();

            output_->setText(
                "Private key (d):\n" + QString::fromStdString(proto->keyPair().privateKey.toString(16)) +
                "\n\nPublic key (Q): \n" +
                "x = " + QString::fromStdString(proto->keyPair().publicKey.x.toString(16))+
                "\n y = " + QString::fromStdString(proto->keyPair().publicKey.y.toString(16)));
            });
        }
    }
} // namespace ecc::gui
