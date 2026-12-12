#include "headers/GaussianGenerator.h"

#include <vector>
#include <cmath>
#include <cstdlib>

GaussianGenerator::GaussianGenerator(int _seed, double _moyenne, double _ecart_type): TimeSeriesGenerator(_seed), moyenne(_moyenne), ecart_type(_ecart_type) {}

std::vector<double> GaussianGenerator::generateTimeSeries(int _taille) {
    double u1, u2;
    srand(seed);
    std::vector<double> result(_taille);

    for (int i = 0; i < _taille; i++) {
        u1 = (rand() + 1.0) / (RAND_MAX + 1.0);
        u2 = (rand() + 1.0) / (RAND_MAX + 1.0);

        double z = sqrt(-2.0 * log(u1)) * cos(2 * M_PI * u2);
        result[i] = this->moyenne + this->ecart_type * z;
    }

    return result;
}