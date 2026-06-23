#ifndef __NEURON_HPP
#define __NEURON_HPP

#include <cmath>
#include <vector>

class Neuron{
    std::vector <double> weights;
    double preActivation;
    double activatedOutput;
    double outputDerivative;
    double error;
    double alpha;

    public:
        Neuron(int , int);
        ~Neuron();
        void initializeWeights(int previousLayer);
        void setError(double);
        void setWeight(double, int);
        double calculatePreActivation(std::vector<double>);
        double calculateOutputDerivative();
        double sigmoid();
        double activate();
        double leakyRelu();
        double inverseSqrtRelu();
        double getOutput();
        double getOutputDerivative();
        double getError();
        std::vector<double> getWeights();

};

#endif