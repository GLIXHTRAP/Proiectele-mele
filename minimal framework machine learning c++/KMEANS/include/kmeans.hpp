#ifndef KMEANS_HPP
#define KMEANS_HPP

#include "common.hpp"
#include <unordered_set>
#include <limits>
#include <cmath>
#include <map>
#include <vector>
#include <cstdlib>
#include <stdint.h>
#include "data_handler.hpp"

typedef struct cluster{

    std::vector<double> *centroid;
    std::vector<data *> *cluster_points;
    std::map<int, int> class_counts;
    int most_frequent_class;

    cluster(data *initial_point){
        centroid = new std::vector<double>;
        cluster_points = new std::vector<data *>;
        for(auto value: *(initial_point->get_feature_vector())){
            centroid -> push_back(value);
        }
        cluster_points ->push_back(initial_point);
        class_counts[initial_point -> get_label()] = 1;
        most_frequent_class = initial_point -> get_label();
    }

    ~cluster(){
        delete centroid;
        delete cluster_points;   // doar vectorul; exemplele apartin data_handler
    }

    cluster(const cluster &) = delete;
    cluster &operator=(const cluster &) = delete;

    // actualizeaza centroidul ca medie incrementala (toate trasaturile)
    void add_to_cluster(data *point){
        size_t previous_size = cluster_points->size();
        cluster_points -> push_back(point);
        const uint8_t *p = point -> get_feature_vector() -> data();
        double *c = centroid -> data();
        size_t n = centroid -> size();
        double new_size = (double) cluster_points -> size();
        for(size_t i = 0; i < n; i++){
            c[i] = (c[i] * previous_size + p[i]) / new_size;
        }

        class_counts[point->get_label()]++;
        set_most_frequent_class();
    }

    void set_most_frequent_class(){
        int best_class = most_frequent_class;
        int freq = 0;
        for(auto kv : class_counts){
            if(kv.second > freq){
                freq = kv.second;
                best_class = kv.first;
            }
        }
        most_frequent_class = best_class;
    }

}cluster_t;


class kmeans: public common_data{
    int num_clusters;
    std::vector<cluster_t *> clusters;
    std::unordered_set <int> used_indexes;

    int nearest_cluster(data *point);
    double evaluate(std::vector<data *> *set);
    void clear_clusters();

    public:
      kmeans(int k);
      ~kmeans();
      kmeans(const kmeans &) = delete;
      kmeans &operator=(const kmeans &) = delete;

      void init_clusters();
      void init_clusters_for_each_class();
      void train();
      double euclidean_distance(std::vector<double> *, data *);
      double validate();
      double test();
};

#endif
