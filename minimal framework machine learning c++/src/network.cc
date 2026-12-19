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
double Network::activate(const std::vector<double> &weights, const std::vector<double> &input){
    double activation = weights.back();
    for(size_t i = 0; i + 1 < weights.size(); i++){
        activation += weights[i] * input[i];
    }
    return activation;
}

double Network::transfer(double activation){
    return 1.0/(1.0 + exp(-activation));
}

double Network::transferDerivative(double output){
    return output * (1 - output);
}

std::vector<double> Network::fprop(data *d){
    std::vector<double> inputs = *d -> get_double_feature_vector();
    for(size_t i = 0; i < layers.size(); i++){
        Layer* layer = layers.at(i);
        std::vector<double> newInputs;
        for(Neuron *n: layer -> neurons){
            double activation = this->activate(n->weights, inputs);
            n -> output = this -> transfer(activation);
            newInputs.push_back(n->output);
        }
        inputs = newInputs;
    }
    return inputs;
}

void Network::bprop(data *d){
    const std::vector<int> &expected = d -> get_class_vector();
    for(int i = (int) layers.size() - 1; i >= 0; i--){
        Layer *layer = layers.at(i);
        std::vector<double> errors;
        if(i != (int) layers.size() - 1){
            for(size_t j = 0; j < layer -> neurons.size(); j++){
                double error = 0.0;
                for(Neuron *n: layers.at(i+1) -> neurons)
                {
                    error += (n->weights.at(j) * n-> delta);
                }
                errors.push_back(error);
            }
        }
        else{
            for(size_t j = 0; j < layer->neurons.size(); j++){
                Neuron *n = layer->neurons.at(j);
                errors.push_back((double) expected.at(j) - n -> output);
            }
        }
        for(size_t j = 0; j < layer-> neurons.size(); j++){
            Neuron *n = layer->neurons.at(j);
            n -> delta = errors.at(j) * this -> transferDerivative(n->output);
        }
    }
}

void Network::updateWeights(data *d)
{
    std::vector<double> inputs = *d -> get_double_feature_vector();
    for(size_t i = 0; i < layers.size(); i++)
    {
        if(i != 0)
        {
            inputs.clear();
            for(Neuron *n : layers.at(i - 1)->neurons)
            {
                inputs.push_back(n->output);
            }
        }
        for(Neuron *n : layers.at(i)->neurons)
        {
            for(size_t j = 0; j < inputs.size(); j++)
            {
                n->weights.at(j) += this->learningRate * n->delta * inputs.at(j);
            }
            n->weights.back() += this->learningRate * n->delta;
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
                tempErrorSum += pow((double) expected.at(j) - outputs.at(j), 2);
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
    dh.normalize();
    dh.split_data();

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
