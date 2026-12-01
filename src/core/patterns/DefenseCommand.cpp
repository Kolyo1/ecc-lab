#include "DefenseCommand.h"

namespace ecc {

DefenseCommand::DefenseCommand(Defender& defender, std::string name, bool enable)
    : defender_(defender), name_(std::move(name)), enable_(enable) {}

void DefenseCommand::execute() {
    if (enable_) defender_.enable(name_);
    else defender_.disable(name_);
}

void DefenseCommand::undo() {
    if (enable_) defender_.disable(name_);
    else defender_.enable(name_);
}

} // namespace ecc
