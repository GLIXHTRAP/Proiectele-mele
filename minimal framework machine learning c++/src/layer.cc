#include "layer.hpp"

Layer::Layer(int previousLayerSize, int currentLayerSize){
    for(int i = 0; i < currentLayerSize; i++){
        neurons.push_back(new Neuron(previousLayerSize));
    }
    this->currentLayerSize = currentLayerSize;
}

Layer::~Layer(){
    for(Neuron *n : neurons) delete n;
}

std::vector<double> Layer::getLayerOutputs(){
    std::vector<double> outputs;
    for(Neuron *n : neurons) outputs.push_back(n->output);
    return outputs;
}

int Layer::getSize(){
    return (int) neurons.size();
}
