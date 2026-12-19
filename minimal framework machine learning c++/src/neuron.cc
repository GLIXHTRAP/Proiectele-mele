#include "neuron.hpp"
#include <cstdlib>

static double generateRandomNumber(double min, double max){
    double random = (double) rand() / RAND_MAX;
    return min + random*(max-min);
}

Neuron::Neuron(int previousLayerSize) : output(0.0), delta(0.0){
    initializeWeights(previousLayerSize);
}

// previousLayerSize ponderi + 1 pentru bias (ultimul element)
void Neuron::initializeWeights(int previousLayerSize){
    weights.clear();
    for(int i = 0; i <= previousLayerSize; i++){
        weights.push_back(generateRandomNumber(-1.0, 1.0));
    }
}
