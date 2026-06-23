#ifndef __NETWORK_HPP
#define __NETWORK_HPP

#include "layer.hpp"
#include "output_layer.hpp"
#include "input_layer.hpp"
#include "hidden_layer.hpp"
#include "data.hpp"
#include "neuron.hpp"
#include "common.hpp"

class Network: public common_data{
    private:
        InputLayer * inputLayer;
        OutputLayer * outputLayer;
        std::vector<HiddenLayer *> hiddenLayers;
        double eta;

    public:
    std::vector<Layer *> layers;
    double learningRate;
    double testPerformance;

        Network(std::vector<int> spec, int, int, double);
        ~Network();

        std::vector<double> fprop(data *d);
        double activate(std::vector<double>, std::vector<double>);
        double transfer(double);
        double transferDerivative(double);
        void bprop(data *d);
        void updateWeights(data *d);
        void train(int);
        double test();
        void validate();
        int predict(data *d);
};
#endif