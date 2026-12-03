#ifndef STP_H
#define STP_H

#include "tsgen.h"
#include <cstdlib>

class StepGenerator : public TimeSeriesGenerator {
public:
    StepGenerator() : TimeSeriesGenerator() {}
    StepGenerator(int s) : TimeSeriesGenerator(s) {}

    std::vector<double> generateTimeSeries(int size) override {
        std::vector<double> series;
        if (size <= 0) return series;
        series.reserve(size);

        std::srand(seed);

        series.push_back(0.0); 
        for (int i = 1; i < size; ++i) {
            if (std::rand() % 2 == 0) {
                series.push_back(static_cast<double>(std::rand() % 101));
            } else {
                series.push_back(series.back());
            }
        }
        return series;
    }
};

#endif 