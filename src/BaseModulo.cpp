#include "BaseModulo.h"

using namespace std;

void BaseModulo::setNext(IModulo* n) {
    next = n;
}

void BaseModulo::pushData(const vector<uint8_t>& data) {
    unique_lock<mutex> lock(mtx);

    if (buffer.size() < 100) {
        buffer.push(data);
        cv.notify_one();
    }
}

void BaseModulo::start() {
    running = true;
    worker = thread(&BaseModulo::run, this);
}

void BaseModulo::stop() {
    running = false;
    cv.notify_all();

    if (worker.joinable())
        worker.join();
}