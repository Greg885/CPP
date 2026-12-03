#ifndef GAU_H
#define GAU_H

#include "tsgen.h"
#include <cmath>
#include <cstdlib>

class GaussianGenerator : public TimeSeriesGenerator {
private:
    double mean;
    double stdDev;

public:
    GaussianGenerator() : TimeSeriesGenerator(), mean(0.0), stdDev(1.0) {}
    GaussianGenerator(int s, double m, double sd) 
        : TimeSeriesGenerator(s), mean(m), stdDev(sd) {}

    std::vector<double> generateTimeSeries(int size) override {
        std::vector<double> series;
        if (size <= 0) return series;
        series.reserve(size);

    std::srand(seed);
        const double PI = 3.14159265358979323846;

    for (int i = 0; i < size; ++i) {
             double u1 = (static_cast<double>(std::rand()) + 1.0) / (static_cast<double>(RAND_MAX) + 1.0);
            double u2 = (static_cast<double>(std::rand()) + 1.0) / (static_cast<double>(RAND_MAX) + 1.0);

            double z0 = std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * PI * u2);
            series.push_back(mean + stdDev * z0);
        }
        return series;
    }
};

#endif 