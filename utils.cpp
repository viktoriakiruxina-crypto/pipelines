#include "utils.h"
#include <iostream>
#include <fstream>
#include <sstream>

void writeLog(const std::string& message) {
    std::ofstream log("actions.log", std::ios::app);
    if (log) {
        log << message << "\n";
    }
}

int inputInt(const std::string& prompt, int minValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        std::istringstream ss(line);
        int value;
        if ((ss >> value) && ss.eof() && value >= minValue) {
            writeLog("Input int: " + std::to_string(value));
            return value;
        }
        std::cout << "Invalid input. Try again.\n";
    }
}

double inputDouble(const std::string& prompt, double minValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        std::istringstream ss(line);
        double value;
        if ((ss >> value) && ss.eof() && value >= minValue) {
            writeLog("Input double: " + std::to_string(value));
            return value;
        }
        std::cout << "Invalid input. Try again.\n";
    }
}

std::string inputString(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        if (!value.empty()) {
            writeLog("Input string: " + value);
            return value;
        }
        std::cout << "Input cannot be empty.\n";
    }
}

bool inputYesNo(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " (y/n): ";
        std::string value;
        std::getline(std::cin, value);
        if (value == "y" || value == "Y") {
            writeLog("Input: yes");
            return true;
        }
        if (value == "n" || value == "N") {
            writeLog("Input: no");
            return false;
        }
        std::cout << "Invalid input. Try again.\n";
    }
}
