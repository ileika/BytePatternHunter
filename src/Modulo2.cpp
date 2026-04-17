#include "Modulo2.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

const vector<uint8_t> PATTERN = {0x00, 0x01};

string patternToString(const vector<uint8_t>& p) {
    ostringstream oss;
    for (size_t i = 0; i < p.size(); ++i) {
        oss << "0x" << hex << uppercase << setw(2) << setfill('0') << (int)p[i];
        if (i + 1 < p.size()) oss << " ";
    }
    return oss.str();
}

void Modulo2::run() {
    int matches = 0;
    int noMatches = 0;

    while (running) {

        unique_lock<mutex> lock(mtx);

        cv.wait(lock, [&] { return !buffer.empty() || !running; });

        if (!running)
            break;

        auto data = buffer.front();
        buffer.pop();

        lock.unlock();

        cout << "Modulo2: Tamano recibido de bufer " << dec<< data.size() << ", buscando.." << patternToString(PATTERN) << "..." << endl;
        cout << "contenido del bufer: [";
        for (size_t i = 0; i < data.size(); ++i) {
            cout << "0x" << hex << uppercase << setw(2) << setfill('0') << (int)data[i];
            if (i + 1 < data.size()) cout << " ";
        }
        cout << "]" << endl;
       // this_thread::sleep_for(chrono::seconds(1));
       

        bool found = false;
        for (size_t i = 0; i + PATTERN.size() <= data.size(); ++i) {
            bool match = true;
            for (size_t j = 0; j < PATTERN.size(); ++j) {
                if (data[i + j] != PATTERN[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                cout << "Modulo2: RESULTADO ENCONTRADO en el indice " << i << "! Reenvio de datos." << endl;
                found = true;
                if (next)
                    next->pushData(data);

                break;
            }
        }

        if (found)
            ++matches;
        else
            ++noMatches;
    }

    cout << "\n========== Resumen Modulo2 ==========" << endl;
    cout << "Total de bufers procesados: " << dec << (matches + noMatches) << endl;
    cout << "Coincidencias (" << patternToString(PATTERN) << " encontradas): " << matches << endl;
    cout << "Sin coincidencia: " << noMatches << endl;
    cout << "=====================================\n" << endl;
}
