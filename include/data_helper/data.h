#ifndef DATA_H
#define DATA_H

#include <vector>
#include <string>
#include <numeric>

class Data {
private:
    std::vector<double> x;
    std::vector<double> y;
    size_t n;
    double meanX;
    double meanY;

    void computeMeans();

public:
    // Constructors
    Data(const std::vector<double>& x, const std::vector<double>& y);
    Data() : n(0), meanX(0.0), meanY(0.0) {}

    // Getters
    const std::vector<double>& getX() const;
    const std::vector<double>& getY() const;
    double getMeanX() const;
    double getMeanY() const;
    size_t getSize() const;

    // CSV I/O
    static Data fromCSV(const std::string& filename, char delimiter = ',');
    void toCSV(const std::string& filename, char delimiter = ',') const;
};

#endif // DATA_H
