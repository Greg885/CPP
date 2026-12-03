#ifndef KNN_H
#define KNN_H

#include "tsdata.h"
#include "similarity.h"
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <map>
#include <stdexcept>

class KNN {
private:
    int k;
    std::string similarity_measure;

    double computeDistance(const std::vector<double>& s1, const std::vector<double>& s2) const {
        if (similarity_measure == "euclidean_distance") {
            return euclidean_distance(s1, s2);
        } else if (similarity_measure == "dtw") {
            return dtw_distance(s1, s2);
        } else if (similarity_measure == "edr") {
            return edr_distance(s1, s2);
        } else {
            throw std::invalid_argument("Mesure de similarite inconnue : " + similarity_measure);
        }
    }

    int predictSingle(const TimeSeriesDataset& trainData, const std::vector<double>& testSeries) const {
        int nTrain = trainData.getNumberOfSamples();
        const std::vector<int>& trainLabels = trainData.getLabels();

        std::vector<std::pair<double, int>> distances;
        distances.reserve(nTrain);

        for (int i = 0; i < nTrain; ++i) {
            double dist = computeDistance(trainData.getSeries(i), testSeries);
            distances.emplace_back(dist, trainLabels[i]);
        }

        std::sort(distances.begin(), distances.end(),
                  [](const std::pair<double, int>& a, const std::pair<double, int>& b) {
                      return a.first < b.first;
                  });

        std::map<int, int> classCounts;
        int limit = std::min(k, nTrain);
        for (int i = 0; i < limit; ++i) {
            classCounts[distances[i].second]++;
        }

        int bestClass = -1;
        int maxCount = -1;
        for (const auto& entry : classCounts) {
            if (entry.second > maxCount) {
                maxCount = entry.second;
                bestClass = entry.first;
            }
        }
        return bestClass;
    }

public:
    KNN(int k_val, const std::string& sim_measure)
        : k(k_val), similarity_measure(sim_measure) {}

    double evaluate(const TimeSeriesDataset& trainData,
                    const TimeSeriesDataset& testData,
                    const std::vector<int>& ground_truth) const {
        int nTest = testData.getNumberOfSamples();
        if (nTest == 0 || static_cast<size_t>(nTest) != ground_truth.size()) {
            return 0.0;
        }

        int correct = 0;
        for (int i = 0; i < nTest; ++i) {
            int ypred = predictSingle(trainData, testData.getSeries(i));
            if (ypred == ground_truth[i]) {
                correct++;
            }
        }

        return static_cast<double>(correct) / nTest;
    }
};

#endif // KNN_H