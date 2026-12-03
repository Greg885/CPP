#ifndef TSGEN_H
#define TSGEN_H

#include <vector>
#include <iostream>
#include <cstdlib>

class TimeSeriesGenerator {
protected:
    int seed;

public:
    TimeSeriesGenerator() : seed(42) {}
    TimeSeriesGenerator(int s) : seed(s) {}
    virtual ~TimeSeriesGenerator() = default;

    virtual std::vector<double> generateTimeSeries(int size) = 0;

    static void printTimeSeries(const std::vector<double>& series) {
        std::cout << "[ ";
        for (size_t i = 0; i < series.size(); ++i) {
            std::cout << series[i] << (i + 1 < series.size() ? ", " : " ");
        }
        std::cout << "]" << std::endl;
    }
};

#endif // TSGEN_H