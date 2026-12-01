#pragma once
#include "ICommand.h"
#include "../attacks/Attacker.h"

namespace ecc {

class AttackCommand : public ICommand {
public:
    AttackCommand(Attacker& attacker, AttackConfig cfg);
    void execute() override;
    void undo() override;
private:
    Attacker& attacker_;
    AttackConfig cfg_;
    AttackResult result_;
};

} // namespace ecc
