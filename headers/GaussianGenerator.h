#ifndef GAUSSIANGENERATOR_H
#define GAUSSIANGENERATOR_H
#include "TimeSeriesGenerator.h"


class GaussianGenerator : public TimeSeriesGenerator {
public:
    GaussianGenerator() = default;
    GaussianGenerator(int seed, double moyenne, double ecart_type);

    std::vector<double> generateTimeSeries(int size) override;

private:
    double moyenne = 0.0;
    double ecart_type = 1.0;
    // U1 U2 ]0;1]
    // Z1 = racine de (-2ln(U1)*cos(2*pi*U2)
    // contient deux éléments : la moyenne et l'écart type
};


#endif
