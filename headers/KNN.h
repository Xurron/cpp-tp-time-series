#ifndef KNN_H
#define KNN_H

#include "TimeSeriesDataset.h"
#include <string>


class KNN {
public:
    KNN (const int k, const std::string similarity_measure);

    int getK() const;
    void setK (const int k);
    float evaluate(TimeSeriesDataset& trainData, TimeSeriesDataset& testData, const std::vector<int>& ground_truth);

private:
    int k;
    std::string similarity_measure;
};


#endif
