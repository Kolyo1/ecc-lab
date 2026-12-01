#include "AttackCommand.h"

namespace ecc {

AttackCommand::AttackCommand(Attacker& attacker, AttackConfig cfg)
    : attacker_(attacker), cfg_(std::move(cfg)) {}

void AttackCommand::execute() {
    result_ = attacker_.launch(cfg_);
}

void AttackCommand::undo() {
    // Cannot truly undo an attack; mark as cancelled
    result_.success = false;
}

} // namespace ecc
