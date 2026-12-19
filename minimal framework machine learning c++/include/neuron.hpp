#ifndef NEURON_HPP
#define NEURON_HPP

#include <cmath>
#include <vector>

class Neuron{
    public:
        std::vector<double> weights;  // weights.back() este bias-ul
        double output;
        double delta;

        explicit Neuron(int previousLayerSize);
        void initializeWeights(int previousLayerSize);
};

#endif
