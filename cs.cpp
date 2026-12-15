#include "cs.h"
#include "utils.h"

int CS::nextId = 1;

CS::CS()
    : id(nextId++), totalShops(1), workingShops(0) {}

int CS::getId() const { return id; }
const std::string& CS::getName() const { return name; }
int CS::getTotalShops() const { return totalShops; }
int CS::getWorkingShops() const { return workingShops; }
const std::string& CS::getStationClass() const { return stationClass; }

double CS::unusedPercent() const {
    if (totalShops == 0) return 0.0;
    return (totalShops - workingShops) * 100.0 / totalShops;
}

void CS::startShop() {
    if (workingShops >= totalShops) {
        std::cout << "all shops are already working.\n";
        return;
    }
    ++workingShops;
    writeLog("CS " + std::to_string(id) + ": shop started, working="
             + std::to_string(workingShops) + "/" + std::to_string(totalShops));
    std::cout << "shop started. working: "
              << workingShops << "/" << totalShops << "\n";
}

void CS::stopShop() {
    if (workingShops <= 0) {
        std::cout << "no shops are working.\n";
        return;
    }
    --workingShops;
    writeLog("CS " + std::to_string(id) + ": shop stopped, working="
             + std::to_string(workingShops) + "/" + std::to_string(totalShops));
    std::cout << "shop stopped. working: "
              << workingShops << "/" << totalShops << "\n";
}

void CS::input() {
    name = inputString("CS name: ");
    totalShops = inputInt("total number of shops: ", 1);
    workingShops = inputInt("shops working now: ", 0);
    while (workingShops > totalShops) {
        std::cout << "working shops cannot exceed total (" << totalShops << ").\n";
        workingShops = inputInt("shops working now: ", 0);
    }
    stationClass = inputString("station class: ");
    writeLog("CS input: id=" + std::to_string(id) + ", name=" + name);
}

void CS::print() const {
    std::cout << "CS id: " << id << "\n"
              << "  name: " << name << "\n"
              << "  total shops: " << totalShops << "\n"
              << "  working shops: " << workingShops << "\n"
              << "  unused shops: " << unusedPercent() << "%\n"
              << "  class: " << stationClass << "\n";
}

void CS::save(std::ostream& out) const {
    out << id << "\n"
        << name << "\n"
        << totalShops << "\n"
        << workingShops << "\n"
        << stationClass << "\n";
}

bool CS::load(std::istream& in) {
    in >> id;
    in.ignore(1000, '\n');
    std::getline(in, name);
    in >> totalShops >> workingShops;
    in.ignore(1000, '\n');
    std::getline(in, stationClass);
    if (in.fail()) return false;
    if (totalShops < 1) return false;
    if (workingShops < 0 || workingShops > totalShops) return false;
    if (id >= nextId) nextId = id + 1;
    return true;
}

int CS::getNextId() { return nextId; }
void CS::setNextId(int value) { nextId = value; }
