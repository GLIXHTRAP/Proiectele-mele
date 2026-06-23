#ifndef __DATA_HANDLER_H
#define __DATA_HANDLER_H

#include <fstream>
#include "stdint.h"
#include "data.hpp"
#include <vector>
#include <string>
#include <map>
#include <unordered_set>

class data_handler{
    std::vector<data *> *data_array;
    std::vector<data *> *training_data;
    std::vector<data *> *test_data;
    std::vector<data *> *validation_data;

    int num_classes;
    int feature_vector_size;
    std::map<uint8_t, int> class_map;
    std::map<std::string, int> classMap;

    const double TRAIN_SET_PERCENT = .1;
    const double TEST_SET_PERCENT = 0.075;
    const double VALIDATION_SET_PERCENT = 0.005;

    public:
        data_handler();
        ~data_handler();

        void read_csv(std::string path, std::string delimiter);
        void read_feature_vector(std::string path);
        void read_feature_labels(std::string path);
        void split_data();
        void count_classes();
        void normalize();
       int getClassCount();
       int getDataArraySize();
       int getTrainingDataSize();
       int getTestDataSize();
       int getValidationSize();
        uint32_t convert_to_little_endian(const unsigned char* bites);
        int get_class_counts();
        std::vector <data *> *get_training_data();
        std::vector <data *> *get_test_data();
        std::vector <data *> *get_validation_data(); 

};

#endif