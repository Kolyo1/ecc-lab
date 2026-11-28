#pragma once
#include <QThread>

namespace ecc::gui {

class WorkerThread : public QThread {
    Q_OBJECT
public:
    explicit WorkerThread(QObject* parent = nullptr) : QThread(parent) {}
protected:
    void run() override {
        emit progress(50);
        emit progress(100);
        emit resultReady();
    }
signals:
    void progress(int percent);
    void resultReady();
};

} // namespace ecc::gui
