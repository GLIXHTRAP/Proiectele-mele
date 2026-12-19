#include "knn.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <stdint.h>
#include "data_handler.hpp"

knn::knn(int val) : k(val){}

knn::knn() : k(1){}
knn::~knn(){}

// Distanta intre doi vectori de octeti, in aritmetica pe intregi (exacta si
// vectorizabila). Euclid: suma patratelor (radacina nu e nevoie ca sa
// ordonam vecinii); cu -DMANHATTAN: suma valorilor absolute.
// Acumulam pe 32 de biti in blocuri de 65536 elemente (nu depasesc 2^32).
static uint64_t raw_distance(const uint8_t *a, const uint8_t *b, size_t n){
    uint64_t total = 0;
    for(size_t base = 0; base < n; base += 65536){
        size_t end = std::min(n, base + 65536);
        uint32_t sum = 0;
        for(size_t i = base; i < end; i++){
            int diff = (int) a[i] - (int) b[i];
#ifdef MANHATTAN
            sum += (uint32_t) (diff < 0 ? -diff : diff);
#else
            sum += (uint32_t) (diff * diff);
#endif
        }
        total += sum;
    }
    return total;
}

static double to_distance(uint64_t raw){
#ifdef MANHATTAN
    return (double) raw;
#else
    return std::sqrt((double) raw);
#endif
}

void knn::select_neighbours(data *query_point, std::vector<candidate_t> &scratch,
                            std::vector<data *> &out) const{
    out.clear();
    size_t n = training_data -> size();
    size_t kk = std::min<size_t>((size_t) std::max(k, 0), n);

    const std::vector<uint8_t> *q = query_point -> get_feature_vector();
    scratch.clear();
    scratch.reserve(n);
    for(data *candidate : *training_data){
        const std::vector<uint8_t> *c = candidate -> get_feature_vector();
        if(q -> size() != c -> size()){
            printf("Error vector size mismatch.\n");
            exit(1);
        }
        scratch.push_back(candidate_t(raw_distance(q -> data(), c -> data(), q -> size()), candidate));
    }

    std::partial_sort(scratch.begin(), scratch.begin() + kk, scratch.end(),
        [](const candidate_t &a, const candidate_t &b){
            return a.first < b.first;
        });

    for(size_t i = 0; i < kk; i++) out.push_back(scratch[i].second);
}

int knn::vote(const std::vector<data *> &nearest){
    std::map <uint8_t, int> class_freq;
    for(data *neighbour : nearest){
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

void knn::find_knearest(data *query_point){
    std::vector<candidate_t> scratch;
    select_neighbours(query_point, scratch, neighbours);
    for(data *neighbour : neighbours){
        neighbour -> set_distance(calculate_distance(query_point, neighbour));
    }
}

void knn::set_k(int val){
    k = val;
}

int knn::predict(){
    return vote(neighbours);
}

// Euclidiana implicit; compileaza cu -DMANHATTAN pentru distanta Manhattan.
double knn::calculate_distance(data* query_point, data* input){
    if(query_point -> get_feature_vector_size() != input -> get_feature_vector_size()){
        printf("Error vector size mismatch.\n");
        exit(1);
    }
    return to_distance(raw_distance(query_point -> get_feature_vector() -> data(),
                                    input -> get_feature_vector() -> data(),
                                    query_point -> get_feature_vector() -> size()));
}

// Procentul de exemple din set clasificate corect. Interogarile sunt
// independente, deci se impart pe fire (OpenMP, daca e activat la compilare).
double knn::evaluate(std::vector<data *> *set) const{
    long total = (long) set -> size();
    long count = 0;
#pragma omp parallel
    {
        std::vector<candidate_t> scratch;
        std::vector<data *> nearest;
#pragma omp for reduction(+:count) schedule(static)
        for(long i = 0; i < total; i++){
            data *query_point = set -> at(i);
            select_neighbours(query_point, scratch, nearest);
            if(vote(nearest) == query_point -> get_label()) count++;
        }
    }
    return ((double) count * 100.0) / (double) total;
}

double knn::validate_performance(){
    if(validation_data -> empty()){
        printf("Validation set is empty.\n");
        return 0.0;
    }
    double current_performance = evaluate(validation_data);
    printf("Validation Perfomance for K = %d: %.3f %%\n", k, current_performance);
    return current_performance;
}

double knn::test_performance(){
    if(test_data -> empty()){
        printf("Test set is empty.\n");
        return 0.0;
    }
    double current_performance = evaluate(test_data);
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
