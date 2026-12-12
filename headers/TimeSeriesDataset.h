#ifndef TIMESERIESDATASET_H
#define TIMESERIESDATASET_H

#include <format>
#include <vector>

class TimeSeriesDataset {
public:
    TimeSeriesDataset(bool znormalise, bool isTrain);

    void addTimeSerie(std::vector<double> data);
    void addTimeSerie(std::vector<double> data, int label);

    double eclidianDistance(const std::vector<double>& s1, const std::vector<double>& s2);
    double DTW(const std::vector<double>& s1, const std::vector<double>& s2);
    double EDR(const std::vector<double>& s1, const std::vector<double>& s2, double epsilon = 0.25);

    std::vector<std::vector<double>> getData() const;
    std::vector<int> getLabels() const;
    int getNumberOfSamples() const;
private:
    bool znormalise;
    bool isTrain;

    std::vector<std::vector<double>> data;
    std::vector<int> labels;

    int maxLength;
    int numberOfSamples;

    std::vector<double> zNormalisation(std::vector<double> data);
};


#endif
