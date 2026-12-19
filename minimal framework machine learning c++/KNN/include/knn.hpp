#ifndef KNN_HPP
#define KNN_HPP

#include <stdint.h>
#include <utility>
#include <vector>
#include "data.hpp"
#include "common.hpp"

// Seturile training/test/validation vin din common_data (set_training_data etc.).
class knn: public common_data{
    typedef std::pair<uint64_t, data *> candidate_t;   // (distanta^2 sau Manhattan, exemplu)

    int k;
    std::vector <data *> neighbours;

    // Cei k vecini cei mai apropiati ai lui query_point, in out. Nu atinge
    // starea clasei, deci poate rula in paralel pe fire diferite.
    void select_neighbours(data *query_point, std::vector<candidate_t> &scratch,
                           std::vector<data *> &out) const;
    static int vote(const std::vector<data *> &nearest);
    double evaluate(std::vector<data *> *set) const;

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
