#ifndef DATA_HPP
#define DATA_HPP

#include <vector>
#include <stdint.h>
#include <stdio.h>

// Un exemplu de date. Clasa detine (si sterge) vectorii pe care ii contine.
class data{
    std::vector <uint8_t> *feature_vector;        // valori brute (ex. pixeli MNIST)
    std::vector <double> *double_feature_vector;  // valori double / normalizate
    std::vector <int> *class_vector;              // one-hot
    uint8_t label;
    int enum_label;
    double distance;

    public:
        data();
        ~data();
        data(const data &) = delete;
        data &operator=(const data &) = delete;

        void set_feature_vector(std::vector<uint8_t> *);
        void set_double_feature_vector(std::vector<double> *);
        void append_to_feature_vector(uint8_t);
        void append_to_feature_vector(double);
        void set_class_vector(int count);   // one-hot dupa enum_label
        void set_label(uint8_t);
        void set_enumerated_label(int);
        void set_distance(double val);

        int get_feature_vector_size();
        int get_double_feature_vector_size();

        uint8_t get_label();
        int get_enumerated_label();

        std::vector<uint8_t> * get_feature_vector();
        std::vector<double> * get_double_feature_vector();
        const std::vector<int> & get_class_vector();

        double get_distance();
};

#endif
