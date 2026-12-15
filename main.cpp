#include <iostream>
#include "pipe.h"
#include "cs.h"
#include "utils.h"

int main() {
    writeLog("application started");

    std::cout << "pipe test\n";
    Pipe p;
    p.input();
    p.print();

    std::cout << " CS test\n";
    CS cs;
    cs.input();
    cs.print();
    cs.startShop();
    cs.stopShop();
    cs.stopShop();  
    cs.print();

    writeLog("application finished");
    return 0;
}
