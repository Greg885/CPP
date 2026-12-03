#ifndef SIMILARITY_H
#define SIMILARITY_H

#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
#include <stdexcept>

// Question 6 : Distance Euclidienne
inline double euclidean_distance(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size()) {
        throw std::invalid_argument("Les series doivent avoir la meme taille pour la distance euclidienne.");
    }
    double sum = 0.0;
    for (size_t i = 0; i < x.size(); ++i) {
        double diff = x[i] - y[i];
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

// Question 7 : Dynamic Time Warping (DTW)
inline double dtw_distance(const std::vector<double>& x, const std::vector<double>& y) {
    size_t L1 = x.size();
    size_t L2 = y.size();
    const double INF = std::numeric_limits<double>::infinity();

    std::vector<std::vector<double>> D(L1 + 1, std::vector<double>(L2 + 1, INF));
    D[0][0] = 0.0;

    for (size_t i = 1; i <= L1; ++i) {
        for (size_t j = 1; j <= L2; ++j) {
            double d = (x[i - 1] - y[j - 1]) * (x[i - 1] - y[j - 1]);
            double minPrev = std::min({
                D[i][j - 1],     // insert
                D[i - 1][j],     // delete
                D[i - 1][j - 1]  // move
            });
            D[i][j] = d + minPrev;
        }
    }
    return std::sqrt(D[L1][L2]);
}

// Question 8 (Bonus) : Edit Distance on Real Sequences (EDR)
inline double edr_distance(const std::vector<double>& x, const std::vector<double>& y, double epsilon = 0.25) {
    size_t L1 = x.size();
    size_t L2 = y.size();

    std::vector<std::vector<int>> dp(L1 + 1, std::vector<int>(L2 + 1, 0));

    for (size_t i = 0; i <= L1; ++i) dp[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= L2; ++j) dp[0][j] = static_cast<int>(j);

    for (size_t i = 1; i <= L1; ++i) {
        for (size_t j = 1; j <= L2; ++j) {
            int subCost = (std::abs(x[i - 1] - y[j - 1]) <= epsilon) ? 0 : 1;
            dp[i][j] = std::min({
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + subCost
            });
        }
    }
    size_t maxLen = std::max(L1, L2);
    return maxLen > 0 ? static_cast<double>(dp[L1][L2]) / maxLen : 0.0;
}

#endif // SIMILARITY_H