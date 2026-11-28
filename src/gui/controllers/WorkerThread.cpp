#include "WorkerThread.h"

namespace ecc::gui {

    void WorkerThread::run(){
        emit progress(50);
        emit progress(100);
        emit resultReady();
    }

} // namespace ecc::gui
