#pragma once
#include <QObject>
#include <QString>
#include <memory>
#include "core/curves/ICurve.h"
#include "core/protocols/ProtocolBase.h"
#include "core/attacks/Attacker.h"
#include "core/defenses/Defender.h"

namespace ecc::gui {

class DemoController : public QObject {
    Q_OBJECT
public:
    explicit DemoController(QObject* parent = nullptr);
public slots:
    void runAttack(const QString& name);
    void toggleDefense(const QString& name, bool on);
    void runBenchmark();
signals:
    void progress(int percent);
    void finished();
private:
    std::shared_ptr<ICurve> curve_;
    std::shared_ptr<ProtocolBase> protocol_;
    Attacker attacker_;
    Defender defender_;
};

} // namespace ecc::gui
