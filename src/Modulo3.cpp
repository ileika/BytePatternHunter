#include "Modulo3.h"
#include <iostream>

using namespace std;

void Modulo3::run() {
    while (running) {

        unique_lock<mutex> lock(mtx);

        cv.wait(lock, [&] { return !buffer.empty() || !running; });

        if (!running)
            break;

        vector<uint8_t> data = buffer.front();
        buffer.pop();

        lock.unlock();

        auto now = chrono::system_clock::now();

        records.push_back({ now, data });

        for (size_t i = 0; i < records.size(); ++i) {
            cout << "Tamano del registro: "
                << records[i].second.size()
                << endl;
        }

        cout << "----------------------" << endl;
    }
}