#include "headers/SinWaveGenerator.h"
#include <vector>
#include <math.h>

SinWaveGenerator::SinWaveGenerator(double _amplitude, double _frequence, double _init, int _seed): amplitude(_amplitude), frequence(_frequence), init(_init), TimeSeriesGenerator(_seed) {}

std::vector<double> SinWaveGenerator::generateTimeSeries(int _taille) {
    std::vector<double> result(_taille);

    for (int i = 0; i < _taille; i++) {
        result[i] = this->amplitude * sin(this->frequence * i + this->init);
    }

    return result;
}