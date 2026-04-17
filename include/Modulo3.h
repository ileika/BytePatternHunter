#pragma once
#include "BaseModulo.h"
#include <vector>
#include <chrono>

using namespace std;

class Modulo3 : public BaseModulo {

    vector<pair<chrono::system_clock::time_point, vector<uint8_t>>> records;

public:
    void run() override;
};
