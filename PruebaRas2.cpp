//Prueba RAS C++
//Leidy Karina Duran Ruiz

#include "Modulo1.h"
#include "Modulo2.h"
#include "Modulo3.h"
#include <thread>
#include <chrono>

using namespace std;

int main() {

    IModulo* m1 = new Modulo1();
    IModulo* m2 = new Modulo2();
    IModulo* m3 = new Modulo3();

    m1->setNext(m2);
    m2->setNext(m3);

    m1->start();
    m2->start();
    m3->start();

    this_thread::sleep_for(chrono::seconds(100));

    m1->stop();
    m2->stop();
    m3->stop();

    delete m1;
    delete m2;
    delete m3;

    return 0;
}
