#include "CommandQueue.h"

namespace ecc {

void CommandQueue::push(std::unique_ptr<ICommand> c) {
    std::lock_guard<std::mutex> lock(mutex_);
    queue_.push(std::move(c));
}

void CommandQueue::runAll() {
    while (true) {
        std::unique_ptr<ICommand> cmd;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (queue_.empty()) return;
            cmd = std::move(queue_.front());
            queue_.pop();
        }
        cmd->execute();
    }
}

} // namespace ecc
