#include "headers/TimeSeriesDataset.h"

#include <math.h>
#include <cmath>
#include <algorithm>

TimeSeriesDataset::TimeSeriesDataset(bool _znormalise, bool _isTrain): znormalise(_znormalise), isTrain(_isTrain), maxLength(0), numberOfSamples(0) {}

void TimeSeriesDataset::addTimeSerie(std::vector<double> _data) {
    if (this->znormalise) {
        _data=this->zNormalisation(_data);
    }
    this->data.push_back(_data);
    this->numberOfSamples++;
    if ((int)_data.size() > this->maxLength) this->maxLength = _data.size();
}

void TimeSeriesDataset::addTimeSerie(std::vector<double> _data, int label) {
    if (this->znormalise) {
        _data = this->zNormalisation(_data);
    }

    this->data.push_back(_data);
    this->labels.push_back(label);
    this->numberOfSamples++;
    if ((int)_data.size() > this->maxLength) this->maxLength = _data.size();
}

std::vector<double> TimeSeriesDataset::zNormalisation(std::vector<double> _data) {
    double moyenne = 0;
    double ecart_type = 0;

    for (double valeur: _data) {
        moyenne += valeur;
    }
    moyenne /= _data.size();

    for (double valeur: _data) {
        ecart_type += (valeur - moyenne) * (valeur - moyenne);
    }
    ecart_type = sqrt(ecart_type / _data.size());

    for (double& valeur: _data) {
        valeur = (valeur - moyenne) / ecart_type;
    }

    return _data;
}

double TimeSeriesDataset::eclidianDistance(const std::vector<double>& _s1, const std::vector<double>& _s2) {
    double distance = 0.0;

    if (_s1.size() != _s2.size()) {
        return -1;
    }

    for (int i = 0; i < _s1.size(); i++) {
        distance += (_s1[i] - _s2[i]) * (_s1[i] - _s2[i]);
    }

    return sqrt(distance);
}

double TimeSeriesDataset::DTW(const std::vector<double>& _s1, const std::vector<double>& _s2) {
    int n = _s1.size();
    int m = _s2.size();
    std::vector<std::vector<double>> matrice(n + 1, std::vector<double>(m + 1, INFINITY));
    matrice[0][0] = 0.0;
    double d;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            d = (_s1[i-1] - _s2[j-1]) * (_s1[i-1] - _s2[j-1]);
            matrice[i][j] = d + std::min(matrice[i-1][j], std::min(matrice[i][j-1], matrice[i-1][j-1]));
        }
    }

    return sqrt(matrice[n][m]);
}

// Edit Distance on Real sequences : deux valeurs "correspondent" si leur écart est <= epsilon
double TimeSeriesDataset::EDR(const std::vector<double>& _s1, const std::vector<double>& _s2, double _epsilon) {
    int n = _s1.size();
    int m = _s2.size();
    std::vector<std::vector<double>> matrice(n + 1, std::vector<double>(m + 1, 0.0));

    for (int i = 0; i <= n; i++) matrice[i][0] = i;
    for (int j = 0; j <= m; j++) matrice[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cout_sub = (std::abs(_s1[i-1] - _s2[j-1]) <= _epsilon) ? 0 : 1;
            matrice[i][j] = std::min(matrice[i-1][j-1] + cout_sub, std::min(matrice[i-1][j] + 1, matrice[i][j-1] + 1));
        }
    }

    return matrice[n][m];
}

std::vector<std::vector<double>> TimeSeriesDataset::getData() const {
    return data;
}

std::vector<int> TimeSeriesDataset::getLabels() const {
    return labels;
}

int TimeSeriesDataset::getNumberOfSamples() const {
    return numberOfSamples;
}
