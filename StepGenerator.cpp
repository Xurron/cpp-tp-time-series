#include "headers/StepGenerator.h"

StepGenerator::StepGenerator(int _seed): TimeSeriesGenerator(_seed) {}

std::vector<double> StepGenerator::generateTimeSeries(int _taille) {
    std::vector<double> result(_taille);

    srand(seed);
    double valeur_precedente = 0.0;

    for (int i = 0; i < _taille; i++) {
        if (i > 0 && rand()%2 == 0) valeur_precedente = rand() % 101;
        result[i] = valeur_precedente;
    }

    return result;
}