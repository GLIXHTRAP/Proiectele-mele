#ifndef DATA_HANDLER_HPP
#define DATA_HANDLER_HPP

#include <fstream>
#include <stdint.h>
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

    double train_set_percent;
    double test_set_percent;
    double validation_set_percent;

    public:
        data_handler();
        ~data_handler();
        data_handler(const data_handler &) = delete;
        data_handler &operator=(const data_handler &) = delete;

        void read_csv(std::string path, std::string delimiter);
        void read_feature_vector(std::string path);
        void read_feature_labels(std::string path);
        void set_split_percents(double train, double test, double validation);
        void split_data();
        void count_classes();
        void normalize();

        // IDX (MNIST) stocheaza intregii in format big-endian.
        uint32_t convert_to_little_endian(const unsigned char* bytes);
        int get_class_counts();
        std::vector <data *> *get_training_data();
        std::vector <data *> *get_test_data();
        std::vector <data *> *get_validation_data();
};

#endif
