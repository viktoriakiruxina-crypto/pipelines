#pragma once
#include <iostream>
#include <string>

class CS {
private:
    static int nextId;
    int id;
    std::string name;
    int totalShops;
    int workingShops;
    std::string stationClass;

public:
    CS();

    int getId() const;
    const std::string& getName() const;
    int getTotalShops() const;
    int getWorkingShops() const;
    const std::string& getStationClass() const;

    double unusedPercent() const;

    void startShop();
    void stopShop();

    void input();
    void print() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);

    static int getNextId();
    static void setNextId(int value);
};
