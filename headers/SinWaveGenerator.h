#ifndef SINWAVEGENERATOR_H
#define SINWAVEGENERATOR_H
#include "TimeSeriesGenerator.h"


class SinWaveGenerator: public TimeSeriesGenerator {
public:
    SinWaveGenerator() = default;
    SinWaveGenerator(double amplitude, double frequence, double init, int seed);
    std::vector<double> generateTimeSeries(int) override;

private:
    double amplitude = 1.0;
    double frequence = 1.0;
    double init = 0.0;
};


#endif
