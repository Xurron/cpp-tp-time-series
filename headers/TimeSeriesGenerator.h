#ifndef TIMESERIESGENERATOR_H
#define TIMESERIESGENERATOR_H
#include <format>
#include <vector>


class TimeSeriesGenerator {
public:
    int seed = 0;

    TimeSeriesGenerator() = default;
    TimeSeriesGenerator(int seed);

    virtual std::vector<double> generateTimeSeries(int) = 0;

    static void printTimeSeries(const std::vector<double> serie);
};


#endif
