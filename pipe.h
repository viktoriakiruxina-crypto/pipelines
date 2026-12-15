#pragma once
#include <iostream>
#include <string>

class Pipe {
private:
    static int nextId;
    int id;
    std::string name;
    double length;
    double diameter;
    bool inRepair;

public:
    Pipe();

    int getId() const;
    const std::string& getName() const;
    double getLength() const;
    double getDiameter() const;
    bool isInRepair() const;

    void setInRepair(bool value);

    void input();
    void print() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);

    static int getNextId();
    static void setNextId(int value);
};
