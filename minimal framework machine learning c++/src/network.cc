#include "network.hpp"
#include "data_handler.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>

Network::Network(std::vector<int> spec, int inputSize, int numClasses, double learningRate)
    : learningRate(learningRate), testPerformance(0.0)
{
    for(size_t i = 0; i < spec.size(); i++){
        if (i == 0) layers.push_back(new Layer(inputSize, spec.at(i)));
        else layers.push_back(new Layer(layers.at(i-1) -> neurons.size(), spec.at(i)));
    }

    int lastSize = layers.empty() ? inputSize : (int) layers.back() -> neurons.size();
    layers.push_back(new Layer(lastSize, numClasses));
}

Network::~Network(){
    for(Layer *l : layers) delete l;
}

// weights.back() este bias-ul
double Network::activate(const std::vector<double> &weights, const double *input){
    size_t n = weights.size() - 1;
    const double *w = weights.data();
    double activation = weights.back();
    for(size_t i = 0; i < n; i++){
        activation += w[i] * input[i];
    }
    return activation;
}

double Network::activate(const std::vector<double> &weights, const std::vector<double> &input){
    return activate(weights, input.data());
}

double Network::transfer(double activation){
    return 1.0/(1.0 + exp(-activation));
}

double Network::transferDerivative(double output){
    return output * (1 - output);
}

std::vector<double> Network::fprop(data *d){
    const double *in = d -> get_double_feature_vector() -> data();
    for(size_t i = 0; i < layers.size(); i++){
        bufOut.clear();
        for(Neuron *n: layers[i] -> neurons){
            n -> output = this -> transfer(this -> activate(n -> weights, in));
            bufOut.push_back(n -> output);
        }
        bufIn.swap(bufOut);   // iesirea acestui strat = intrarea urmatorului
        in = bufIn.data();
    }
    return bufIn;
}

void Network::bprop(data *d){
    const std::vector<int> &expected = d -> get_class_vector();
    int last = (int) layers.size() - 1;
    for(int i = last; i >= 0; i--){
        Layer *layer = layers[i];
        for(size_t j = 0; j < layer -> neurons.size(); j++){
            Neuron *n = layer -> neurons[j];
            double error = 0.0;
            if(i != last){
                for(Neuron *next : layers[i+1] -> neurons){
                    error += next -> weights[j] * next -> delta;
                }
            }
            else{
                error = (double) expected.at(j) - n -> output;
            }
            n -> delta = error * this -> transferDerivative(n -> output);
        }
    }
}

void Network::updateWeights(data *d)
{
    const double *in = d -> get_double_feature_vector() -> data();
    size_t inSize = d -> get_double_feature_vector() -> size();
    for(size_t i = 0; i < layers.size(); i++)
    {
        if(i != 0)
        {
            bufIn.clear();
            for(Neuron *n : layers[i - 1] -> neurons)
            {
                bufIn.push_back(n -> output);
            }
            in = bufIn.data();
            inSize = bufIn.size();
        }
        for(Neuron *n : layers[i] -> neurons)
        {
            double step = this -> learningRate * n -> delta;
            double *w = n -> weights.data();
            for(size_t j = 0; j < inSize; j++)
            {
                w[j] += step * in[j];
            }
            n -> weights.back() += step;
        }
    }
}

int Network::predict(data *d)
{
    std::vector<double> outputs = fprop(d);
    return (int) std::distance(outputs.begin(), std::max_element(outputs.begin(), outputs.end()));
}

void Network::train(int numEpochs)
{
    for(int i = 0; i < numEpochs; i++)
    {
        double sumError = 0.0;
        for(data *d : *this->training_data)
        {
            std::vector<double> outputs = fprop(d);
            const std::vector<int> &expected = d -> get_class_vector();
            double tempErrorSum = 0.0;
            for(size_t j = 0; j < outputs.size(); j++)
            {
                double diff = (double) expected.at(j) - outputs.at(j);
                tempErrorSum += diff * diff;
            }
            sumError += tempErrorSum;
            bprop(d);
            updateWeights(d);
        }
        printf("Iteration: %d \t Error=%.4f\n", i, sumError);
    }
}

double Network::test()
{
    double numCorrect = 0.0;
    double count = 0.0;
    for(data *d : *this->test_data)
    {
        count++;
        int index = predict(d);
        if(d -> get_class_vector().at(index) == 1) numCorrect++;
    }

    testPerformance = count > 0 ? (numCorrect / count) : 0.0;
    return testPerformance;
}

void Network::validate()
{
    double numCorrect = 0.0;
    double count = 0.0;
    for(data *d : *this->validation_data)
    {
        count++;
        int index = predict(d);
        if(d -> get_class_vector().at(index) == 1) numCorrect++;
    }
    printf("Validation Performance: %.4f\n", count > 0 ? numCorrect / count : 0.0);
}

// Exemplu: ./bin/network [fisier.csv]                       (iris, implicit)
//          ./bin/network imagini-idx etichete-idx           (compilat cu MNIST=1)
int
main(int argc, char **argv)
{
    data_handler dh;
#ifdef MNIST
    dh.read_feature_vector(argc > 1 ? argv[1] : "../train-images-idx3-ubyte");
    dh.read_feature_labels(argc > 2 ? argv[2] : "../train-labels-idx1-ubyte");
    dh.count_classes();
#else
    dh.read_csv(argc > 1 ? argv[1] : "../iris.data", ",");
    dh.set_split_percents(0.7, 0.2, 0.1);  // seturi mici (iris) -> impartire clasica
#endif
    dh.split_data();
    dh.normalize();   // dupa split: normalizeaza doar exemplele folosite (mai putina memorie)

    std::vector<int> hiddenLayers = {10};
    Network net(
        hiddenLayers,
        dh.get_training_data()->at(0)->get_double_feature_vector()->size(),
        dh.get_class_counts(),
        0.25);
    net.set_training_data(dh.get_training_data());
    net.set_test_data(dh.get_test_data());
    net.set_validation_data(dh.get_validation_data());
    net.train(15);
    net.validate();
    printf("Test Performance: %.3f\n", net.test());
    return 0;
}
