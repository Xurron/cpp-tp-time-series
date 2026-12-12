#ifndef STEPGENERATOR_H
#define STEPGENERATOR_H
#include "TimeSeriesGenerator.h"


class StepGenerator : public TimeSeriesGenerator {
public:
    StepGenerator() = default;
    StepGenerator(int seed);

    std::vector<double> generateTimeSeries(int) override;
};


#endif
