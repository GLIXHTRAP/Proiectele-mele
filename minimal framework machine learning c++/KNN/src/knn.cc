#include "knn.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <utility>
#include <stdint.h>
#include "data_handler.hpp"

knn::knn(int val) : k(val){}

knn::knn() : k(1){}
knn::~knn(){}

// Cei k vecini cei mai apropiati; partial_sort in loc de scanari repetate
// (varianta veche sarea peste distante egale si folosea un index vechi).
void knn::find_knearest(data *query_point){
    neighbours.clear();
    size_t n = training_data -> size();
    size_t kk = std::min<size_t>((size_t) std::max(k, 0), n);

    std::vector<std::pair<double, data *> > dist;
    dist.reserve(n);
    for(data *candidate : *training_data){
        double distance = calculate_distance(query_point, candidate);
        candidate -> set_distance(distance);
        dist.push_back(std::make_pair(distance, candidate));
    }

    std::partial_sort(dist.begin(), dist.begin() + kk, dist.end(),
        [](const std::pair<double, data *> &a, const std::pair<double, data *> &b){
            return a.first < b.first;
        });

    for(size_t i = 0; i < kk; i++) neighbours.push_back(dist[i].second);
}

void knn::set_k(int val){
    k = val;
}

int knn::predict(){
    std::map <uint8_t, int> class_freq;
    for(data *neighbour : neighbours){
        class_freq[neighbour -> get_label()]++;
    }

    int best = 0;
    int max = 0;
    for(auto kv: class_freq){
        if(kv.second > max){
            max = kv.second;
            best = kv.first;
        }
    }
    return best;
}

// Euclidiana implicit; compileaza cu -DMANHATTAN pentru distanta Manhattan.
double knn::calculate_distance(data* query_point, data* input){
    double distance = 0.0;
    if(query_point -> get_feature_vector_size() != input -> get_feature_vector_size()){
        printf("Error vector size mismatch.\n");
        exit(1);
    }
    const std::vector<uint8_t> *a = query_point -> get_feature_vector();
    const std::vector<uint8_t> *b = input -> get_feature_vector();
    for(size_t i = 0; i < a -> size(); i++){
        double diff = (double) a -> at(i) - (double) b -> at(i);
#ifdef MANHATTAN
        distance += std::fabs(diff);
#else
        distance += diff * diff;
#endif
    }
#ifdef MANHATTAN
    return distance;
#else
    return std::sqrt(distance);
#endif
}

double knn::validate_performance(){
    if(validation_data -> empty()){
        printf("Validation set is empty.\n");
        return 0.0;
    }
    double current_performance = 0;
    int count = 0;
    int data_index = 0;
    for(data *query_point : *validation_data){
        find_knearest(query_point);
        int prediction = predict();
        if(prediction == query_point -> get_label()){
            count++;
        }
        data_index++;
        printf("Current Performance = %.3f %%\n", ((double)count*100.0)/((double)data_index));
    }
    current_performance = ((double)count*100.0)/((double)validation_data->size());
    printf("Validation Perfomance for K = %d: %.3f %%\n", k, current_performance);
    return current_performance;
}

double knn::test_performance(){
    if(test_data -> empty()){
        printf("Test set is empty.\n");
        return 0.0;
    }
    double current_performance = 0;
    int count = 0;
    for(data *query_point: *test_data){
        find_knearest(query_point);
        int prediction = predict();
        if(prediction == query_point -> get_label()) count++;
    }
    current_performance = ((double)count*100.0)/((double)test_data->size());
    printf("Tested Performance = %.3f %%\n", current_performance);
    return current_performance;
}

// Exemplu: ./bin/knn [imagini-idx etichete-idx]
int main(int argc, char **argv){
    data_handler dh;
    dh.read_feature_vector(argc > 1 ? argv[1] : "../train-images-idx3-ubyte");
    dh.read_feature_labels(argc > 2 ? argv[2] : "../train-labels-idx1-ubyte");
    dh.split_data();
    dh.count_classes();

    knn knearest;
    knearest.set_training_data(dh.get_training_data());
    knearest.set_test_data(dh.get_test_data());
    knearest.set_validation_data(dh.get_validation_data());

    double performance = 0;
    double best_performance = 0;
    int best_k = 1;

    for(int i = 1; i <= 4; i++){
        knearest.set_k(i);
        performance = knearest.validate_performance();
        if(i == 1 || performance > best_performance){
            best_performance = performance;
            best_k = i;
        }
    }

    knearest.set_k(best_k);
    knearest.test_performance();
    return 0;
}
