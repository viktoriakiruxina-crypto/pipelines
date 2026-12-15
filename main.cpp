#include <iostream>
#include "pipe.h"
#include "utils.h"

int main() {
    writeLog("application started");

    std::cout << "pipe test\n";
    Pipe p;
    p.input();
    p.print();

    std::cout << "next pipe id would be: " << Pipe::getNextId() << "\n";

    writeLog("application finished");
    return 0;
}
