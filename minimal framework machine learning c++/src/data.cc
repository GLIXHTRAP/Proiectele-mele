#include "data.hpp"

data::data()
    : feature_vector(new std::vector<uint8_t>),
      double_feature_vector(new std::vector<double>),
      class_vector(new std::vector<int>),
      label(0), enum_label(0), distance(0.0){}

data::~data(){
    delete feature_vector;
    delete double_feature_vector;
    delete class_vector;
}

void data::set_feature_vector(std::vector<uint8_t> *vect){
    if(vect != feature_vector){
        delete feature_vector;
        feature_vector = vect;
    }
}

void data::set_double_feature_vector(std::vector<double> *vect){
    if(vect != double_feature_vector){
        delete double_feature_vector;
        double_feature_vector = vect;
    }
}

void data::append_to_feature_vector(uint8_t val){
    feature_vector -> push_back(val);
}

void data::append_to_feature_vector(double val){
    double_feature_vector -> push_back(val);
}

void data::set_label(uint8_t val){
    label = val;
}

void data::set_enumerated_label(int val){
    enum_label = val;
}

// One-hot dupa eticheta enumerata (0..count-1), nu dupa valoarea bruta a
// etichetei, ca sa mearga si cu etichete care nu sunt 0..count-1.
void data::set_class_vector(int count){
    class_vector -> assign(count, 0);
    if(enum_label >= 0 && enum_label < count){
        (*class_vector)[enum_label] = 1;
    }
}

void data::set_distance(double val){
    distance = val;
}

int data::get_feature_vector_size(){
    return (int) feature_vector -> size();
}

int data::get_double_feature_vector_size(){
    return (int) double_feature_vector -> size();
}

uint8_t data::get_label(){
    return label;
}

int data::get_enumerated_label(){
    return enum_label;
}

std::vector<uint8_t> * data::get_feature_vector(){
    return feature_vector;
}

std::vector<double> * data::get_double_feature_vector(){
    return double_feature_vector;
}

const std::vector<int> & data::get_class_vector(){
    return *class_vector;
}

double data::get_distance(){
    return distance;
}
