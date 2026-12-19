#ifndef KNN_HPP
#define KNN_HPP

#include <vector>
#include "data.hpp"
#include "common.hpp"

// Seturile training/test/validation vin din common_data (set_training_data etc.).
class knn: public common_data{
    int k;
    std::vector <data *> neighbours;

    public:
        knn(int);
        knn();
        ~knn();

        void find_knearest(data *query_point);
        void set_k(int val);

        int predict();
        double calculate_distance(data* query_point, data* input);
        double validate_performance();
        double test_performance();
};

#endif
