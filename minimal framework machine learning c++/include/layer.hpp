#ifndef LAYER_HPP
#define LAYER_HPP

#include "neuron.hpp"
#include <vector>

class Layer{
    public:
        int currentLayerSize;
        std::vector<Neuron *> neurons;

        Layer(int previousLayerSize, int currentLayerSize);
        ~Layer();
        Layer(const Layer &) = delete;             // neuronii sunt detinuti cu pointeri
        Layer &operator=(const Layer &) = delete;

        std::vector<double> getLayerOutputs();
        int getSize();
};

#endif
