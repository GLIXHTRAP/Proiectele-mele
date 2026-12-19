#include "common.hpp"

common_data::common_data()
    : training_data(nullptr), test_data(nullptr), validation_data(nullptr){}

common_data::~common_data(){}

void common_data::set_training_data(std::vector<data *> *vect){
    training_data = vect;
}

void common_data::set_test_data(std::vector<data *> *vect){
    test_data = vect;
}

void common_data::set_validation_data(std::vector<data *> *vect){
    validation_data = vect;
}
