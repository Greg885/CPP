
#ifndef TSDATA_H
#define TSDATA_H

#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>

class TimeSeriesDataset {
private:
    bool znormalize;
    bool isTrain;
    std::vector<double> data;
    std::vector<int> labels;
    int maxLength;
    int numberOfSamples;

    std::vector<double> normalizeSeries(const std::vector<double>& series) const {
        if (series.empty()) return series;

        double sum = std::accumulate(series.begin(), series.end(), 0.0);
        double mean = sum / series.size();

        double sq_sum = 0.0;
        for (double val : series) {
            sq_sum += (val - mean) * (val - mean);
        }
        double std_dev = std::sqrt(sq_sum / series.size());

        std::vector<double> norm;
        norm.reserve(series.size());
        for (double val : series) {
            if (std_dev > 1e-12) {
                norm.push_back((val - mean) / std_dev);
            } else {
                norm.push_back(0.0);
            }
        }
        return norm;
    }

public:
    TimeSeriesDataset(bool znorm, bool train)
        : znormalize(znorm), isTrain(train), maxLength(0), numberOfSamples(0) {}

    void addTimeSeries(const std::vector<double>& series, int label) {
        std::vector<double> processed = znormalize ? normalizeSeries(series) : series;
        data.insert(data.end(), processed.begin(), processed.end());
        labels.push_back(label);
        maxLength = std::max(maxLength, static_cast<int>(processed.size()));
        numberOfSamples++;
    }

    void addTimeSeries(const std::vector<double>& series) {
        std::vector<double> processed = znormalize ? normalizeSeries(series) : series;
        data.insert(data.end(), processed.begin(), processed.end());
        maxLength = std::max(maxLength, static_cast<int>(processed.size()));
        numberOfSamples++;
    }

    int getNumberOfSamples() const { return numberOfSamples; }
    int getMaxLength() const { return maxLength; }
    const std::vector<int>& getLabels() const { return labels; }

    std::vector<double> getSeries(int index) const {
        int start = index * maxLength;
        return std::vector<double>(data.begin() + start, data.begin() + start + maxLength);
    }
};

#endif // TSDATA_H