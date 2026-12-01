#include "gui/views/AttackPanel.h"
#include "core/attacks/AttackFactory.h"
#include "core/attacks/AttackConfigBuilder.h"
#include "core/attacks/Attacker.h"
#include "core/curves/CurveFactory.h"
#include "core/protocols/ECDSA.h"
#include "core/strategies/DoubleAndAdd.h"
#include <QVBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>

namespace ecc::gui {

AttackPanel::AttackPanel(QWidget* parent) : QWidget(parent) {
    auto layout = new QVBoxLayout(this);

    auto combo = new QComboBox(this);
    for (const char* n : {"NonceReuse", "InvalidCurve", "PohligHellman", "Timing"}) {
        combo->addItem(n);
    }
    layout->addWidget(combo);

    auto btn = new QPushButton("Run Attack", this);
    layout->addWidget(btn);

    auto result = new QLabel("Ready", this);
    layout->addWidget(result);

    auto steps = new QTextEdit(this);
    steps->setReadOnly(true);
    layout->addWidget(steps);

    connect(btn, &QPushButton::clicked, this, [combo, result, steps]() {
        result->setText("Running...");
        steps->clear();
        try {
            CurveFactory::registerStandardCurves();
            std::string curveName = "smooth-11";
            if (combo->currentText() == "NonceReuse") curveName = "tiny-17";
            if (combo->currentText() == "InvalidCurve") curveName = "tiny-17";
            if (combo->currentText() == "Timing") curveName = "tiny-17";
            auto curve = CurveFactory::create(curveName);
            if (!curve) curve = CurveFactory::create("smooth-11");
            std::shared_ptr<ICurve> sc(curve.release());
            auto protocol = std::make_shared<ECDSA>(sc, std::make_shared<DoubleAndAdd>());
            protocol->generateKeys();
            auto attack = AttackFactory::create(combo->currentText().toStdString(), sc, protocol);
            if (!attack) { result->setText("Unknown attack"); return; }

            AttackConfig cfg = AttackConfigBuilder()
                .name(combo->currentText().toStdString())
                .samples(50)
                .target(protocol->keyPair().privateKey)
                .targetPub(protocol->keyPair().publicKey)
                .build();

            Attacker a;
            a.setAttack(std::shared_ptr<IAttack>(attack.release()));
            auto r = a.launch(cfg);

            result->setText(QString("Success: %1 | Elapsed: %2 ms")
                .arg(r.success ? "YES" : "NO").arg(r.elapsedMs));
            for (auto& s : r.steps) steps->append(QString::fromStdString("- " + s));
            if (r.success) steps->append("Recovered: " + QString::fromStdString(r.recoveredKey.toString(16)));
        } catch (const std::exception& e) {
            result->setText(QString("Error: %1").arg(e.what()));
        }
    });
}

} // namespace ecc::gui
