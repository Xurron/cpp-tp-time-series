#include "headers/SinWaveGenerator.h"
#include "headers/StepGenerator.h"
#include "headers/GaussianGenerator.h"
#include "headers/TimeSeriesDataset.h"
#include "headers/KNN.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    TimeSeriesDataset trainData(false, true), testData(false, false);

    GaussianGenerator gsg;
    SinWaveGenerator swg;
    StepGenerator stg;

    vector<double> gaussian1 = gsg.generateTimeSeries(11);
    trainData.addTimeSerie(gaussian1, 0);
    vector<double> gaussian2 = gsg.generateTimeSeries(11);
    trainData.addTimeSerie(gaussian2, 0);

    vector<double> sin1 = swg.generateTimeSeries(11);
    trainData.addTimeSerie(sin1, 1);
    vector<double> sin2 = swg.generateTimeSeries(11);
    trainData.addTimeSerie(sin2, 1);

    vector<double> step1 = stg.generateTimeSeries(11);
    trainData.addTimeSerie(step1, 2);
    vector<double> step2 = stg.generateTimeSeries(11);
    trainData.addTimeSerie(step2, 2);

    vector<int> ground_truth;
    testData.addTimeSerie(gsg.generateTimeSeries(11));
    ground_truth.push_back(0);

    testData.addTimeSerie(swg.generateTimeSeries(11));
    ground_truth.push_back(1);

    testData.addTimeSerie(stg.generateTimeSeries(11));
    ground_truth.push_back(2);

    KNN knn_1(1, "dtw");

    cout << knn_1.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_2(2, "euclidean_distance");

    cout << knn_2.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_3(3, "euclidean_distance");

    cout << knn_3.evaluate(trainData, testData, ground_truth) << endl;

    KNN knn_4(1, "edr");

    cout << knn_4.evaluate(trainData, testData, ground_truth) << endl;
}