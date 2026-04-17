#pragma once
#include <vector>
#include <cstdint>

using namespace std;

class IModulo {
public:
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void pushData(const vector<uint8_t>& data) = 0;
    virtual void setNext(IModulo* next) = 0;
    virtual ~IModulo() {}
};