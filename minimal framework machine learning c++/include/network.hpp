#ifndef NETWORK_HPP
#define NETWORK_HPP

#include "layer.hpp"
#include "data.hpp"
#include "neuron.hpp"
#include "common.hpp"
#include <vector>

class Network: public common_data{
    // buffere refolosite intre apeluri (evita alocari la fiecare exemplu)
    std::vector<double> bufIn, bufOut;

    public:
        std::vector<Layer *> layers;
        double learningRate;
        double testPerformance;

        // spec = dimensiunile straturilor ascunse; stratul de iesire are numClasses neuroni
        Network(std::vector<int> spec, int inputSize, int numClasses, double learningRate);
        ~Network();
        Network(const Network &) = delete;
        Network &operator=(const Network &) = delete;

        std::vector<double> fprop(data *d);
        double activate(const std::vector<double> &weights, const double *input);
        double activate(const std::vector<double> &weights, const std::vector<double> &input);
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
