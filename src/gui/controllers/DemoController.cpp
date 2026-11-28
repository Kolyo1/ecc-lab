#include "DemoController.h"
#include "WorkerThread.h"
#include "core/curves/CurveFactory.h"
#include "core/strategies/DoubleAndAdd.h"
#include "core/attacks/AttackFactory.h"
#include "core/attacks/AttackConfigBuilder.h"
#include "core/attacks/Attacker.h"
#include "core/defenses/ConstantTimeDefense.h"
#include "core/defenses/PointValidationDefense.h"
#include "core/defenses/DeterministicNonceDefense.h"
#include "core/defenses/StrongCurveDefense.h"
#include <memory>


namespace ecc::gui {

    DemoController::DemoController(QObject* parent) : QObject(parent) {
        CurveFactory::registerStandardCurves();
        curve_ = CurveFactory::create("secp256k1");
        std::shared_ptr<ICurve> sharedCurve(curve_.release());
        curve_ = sharedCurve;
        protocol_ = std::make_shared<ECDSA>(curve_, std::make_shared<DoubleAndAdd>());

        defender_.addDefense(std::make_shared<ConstantTimeDefense>(curve_));
        defender_.addDefense(std::make_shared<PointValidationDefense>(protocol_));
        defender_.addDefense(std::make_shared<DeterministicNonceDefense>(std::dynamic_pointer_cast<ECDSA>(protocol_)));
        defender_.addDefense(std::make_shared<StrongCurveDefense>(protocol_, curve_));
    }

    void DemoController::runAttack(const QString& name){
        emit progress(0);
        
        auto attack = AttackFactory::create(name.toStdString(), curve_, protocol_);
        if(!attack){
            emit progress(100);
            emit finished();
            return;
        }

        Attacker attacker;
        attacker.setAttack(std::shared_ptr<IAttack>(attack.release()));

        AttackConfig cfg = AttackConfigBuilder()
        .name(name.toStdString())
        .samples(100)
        .targetPub(protocol_->keyPair().publicKey)
        .build();

        WorkerThread* worker = new WorkerThread(this);
        connect(worker, &WorkerThread::progress, this, &DemoController::progress);
        connect(worker, &WorkerThread::resultReady, this, [this, attacker= std:move(attacker), cfg]() mutable{
            auto result = attacker.launch(cfg);
        })
        worker->start();
    }

    void DemoController::toggleDefense(const QString& name, bool on){
        if(on) defender_.enable(name.toStdString());
        else defender_.disable(name.toStdString());
    }

    void DemoController::runBenchmark(){
        emit finished();
    }
} // namespace ecc::gui
