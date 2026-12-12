#include "headers/TimeSeriesGenerator.h"

#include <iostream>
#include <ostream>

TimeSeriesGenerator::TimeSeriesGenerator(int _seed): seed(_seed) {}

void TimeSeriesGenerator::printTimeSeries(std::vector<double> _serie) {
    for (double s : _serie) {
        std::cout << s <<std::endl;
    }
}