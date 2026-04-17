#pragma once
#include "IModulo.h"
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

class BaseModulo : public IModulo {
protected:
    queue<vector<uint8_t>> buffer;
    mutex mtx;
    condition_variable cv;
    thread worker;
    bool running = false;
    IModulo* next = nullptr;

public:
    void setNext(IModulo* n) override;
    void pushData(const vector<uint8_t>& data) override;
    void start() override;
    void stop() override;

    virtual void run() = 0;
};