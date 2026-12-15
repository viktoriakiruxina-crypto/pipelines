#pragma once
#include <string>

void writeLog(const std::string& message);

int inputInt(const std::string& prompt, int minValue = 0);

double inputDouble(const std::string& prompt, double minValue = 0.0);

std::string inputString(const std::string& prompt);

bool inputYesNo(const std::string& prompt);