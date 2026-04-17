#include "Modulo1.h"
#include <iostream>
#include <cstdlib>
#include <chrono>

using namespace std;

void Modulo1::run() {
    while (running) {

        vector<uint8_t> data(rand() % 100 + 1);

        for (size_t i = 0; i < data.size(); ++i) 
        {
            data[i] = rand() % 256;
        }

        if (next)
            next->pushData(data);

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}
