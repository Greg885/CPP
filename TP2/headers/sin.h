#ifndef SIN_H
#define SIN_H

#include "tsgen.h"
#include <cmath>

class SinWaveGenerator : public TimeSeriesGenerator {
private:
    double amplitude;
    double frequency;
    double phase;

public:
    SinWaveGenerator() : TimeSeriesGenerator(), amplitude(1.0), frequency(1.0), phase(0.0) {}
    SinWaveGenerator(int s, double a, double w, double p)
        : TimeSeriesGenerator(s), amplitude(a), frequency(w), phase(p) {}

    std::vector<double> generateTimeSeries(int size) override {
        std::vector<double> series;
        if (size <= 0) return series;
        series.reserve(size);

        for (int x = 0; x < size; ++x) {
            series.push_back(amplitude * std::sin(frequency * x + phase));
        }
        return series;
    }
};

#endif // SIN_H