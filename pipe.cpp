#include "pipe.h"
#include "utils.h"

int Pipe::nextId = 1;

Pipe::Pipe()
    : id(nextId++), length(0.0), diameter(0.0), inRepair(false) {}

int Pipe::getId() const { return id; }
const std::string& Pipe::getName() const { return name; }
double Pipe::getLength() const { return length; }
double Pipe::getDiameter() const { return diameter; }
bool Pipe::isInRepair() const { return inRepair; }

void Pipe::setInRepair(bool value) { inRepair = value; }

void Pipe::input() {
    name = inputString("pipe name: ");
    length = inputDouble("length (km): ", 0.0);
    diameter = inputDouble("diameter (mm): ", 0.0);
    inRepair = inputYesNo("is it under repair?");
    writeLog("pipe input: id=" + std::to_string(id) + ", name=" + name);
}

void Pipe::print() const {
    std::cout << "Pipe id: " << id << "\n"
              << "  name: " << name << "\n"
              << "  length: " << length << " km\n"
              << "  diameter: " << diameter << " mm\n"
              << "  in repair: " << (inRepair ? "yes" : "no") << "\n";
}

void Pipe::save(std::ostream& out) const {
    out << id << "\n"
        << name << "\n"
        << length << "\n"
        << diameter << "\n"
        << inRepair << "\n";
}

bool Pipe::load(std::istream& in) {
    in >> id;
    in.ignore(1000, '\n');
    std::getline(in, name);
    in >> length >> diameter >> inRepair;
    if (in.fail()) return false;
    if (id >= nextId) nextId = id + 1;
    return true;
}

int Pipe::getNextId() { return nextId; }
void Pipe::setNextId(int value) { nextId = value; }
