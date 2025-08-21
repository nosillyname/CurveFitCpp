#include "data_helper/data.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

// Constructor
Data::Data(const std::vector<double>& x, const std::vector<double>& y) 
    : x(x), y(y), n(x.size()) {
    if (x.size() != y.size()) {
        throw std::invalid_argument("X and Y vectors must be of the same length");
    }
    computeMeans();
}

// Getters
const std::vector<double>& Data::getX() const { return x; }
const std::vector<double>& Data::getY() const { return y; }
double Data::getMeanX() const { return meanX; }
double Data::getMeanY() const { return meanY; }
size_t Data::getSize() const { return n; }

// compute mean values
void Data::computeMeans() {
    if (n == 0) { meanX = meanY = 0.0; return; }
    meanX = std::accumulate(x.begin(), x.end(), 0.0) / n;
    meanY = std::accumulate(y.begin(), y.end(), 0.0) / n;
}

// Load Data from CSV
Data Data::fromCSV(const std::string& filename, char delimiter) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::vector<double> xVals, yVals;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string xStr, yStr;

        if (!std::getline(ss, xStr, delimiter)) continue;
        if (!std::getline(ss, yStr, delimiter)) continue;

        try {
            double xVal = std::stod(xStr);
            double yVal = std::stod(yStr);
            xVals.push_back(xVal);
            yVals.push_back(yVal);
        } catch (...) {
            // Skip invalid lines
            continue;
        }
    }

    file.close();
    return Data(xVals, yVals);
}

// Save Data to CSV
void Data::toCSV(const std::string& filename, char delimiter) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    for (size_t i = 0; i < n; ++i) {
        file << x[i] << delimiter << y[i] << "\n";
    }

    file.close();
}
