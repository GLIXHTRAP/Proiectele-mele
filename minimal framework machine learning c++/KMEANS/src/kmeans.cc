#include "kmeans.hpp"
#include <algorithm>
#include <cstdio>
#include <numeric>
#include <random>

// Ordine aleatoare a indecsilor 0..n-1 (generator comun, ca apelurile
// succesive sa dea ordini diferite).
static std::vector<int> shuffled_indexes(size_t n){
    static std::mt19937 rng(42);
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), rng);
    return order;
}

kmeans::kmeans(int k) : num_clusters(k){}

kmeans::~kmeans(){
    clear_clusters();
}

void kmeans::clear_clusters(){
    for(cluster_t *c : clusters) delete c;
    clusters.clear();
    used_indexes.clear();
}

void kmeans::init_clusters(){
    clear_clusters();
    if(num_clusters < 1 || (size_t) num_clusters > training_data -> size()){
        printf("Error: cannot create %d clusters from %zu training examples.\n",
               num_clusters, training_data -> size());
        exit(1);
    }
    std::vector<int> order = shuffled_indexes(training_data -> size());
    for(int i = 0; i < num_clusters; i++){
        clusters.push_back(new cluster_t(training_data -> at(order[i])));
        used_indexes.insert(order[i]);
    }
}

// Cate un cluster initial pentru primele num_clusters clase distincte intalnite.
void kmeans::init_clusters_for_each_class(){
    clear_clusters();
    std::unordered_set<int> classes_used;
    for(size_t i = 0; i < training_data -> size() && (int) clusters.size() < num_clusters; i++){
        int label = training_data -> at(i) -> get_label();
        if(classes_used.find(label) == classes_used.end()){
            clusters.push_back(new cluster_t(training_data -> at(i)));
            classes_used.insert(label);
            used_indexes.insert((int) i);
        }
    }
}

// Distanta^2 dintre centroid si punct, cu 4 acumulatori independenti si oprire
// timpurie: cand suma partiala depaseste deja `limit`, centroidul nu mai poate
// castiga (termenii sunt >= 0), deci restul nu se mai calculeaza.
static double squared_distance_limited(const double *c, const uint8_t *p, size_t n, double limit){
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    size_t i = 0;
    while(i < n){
        size_t end = std::min(n, i + 64);
        for(; i + 4 <= end; i += 4){
            double d0 = c[i] - p[i], d1 = c[i+1] - p[i+1], d2 = c[i+2] - p[i+2], d3 = c[i+3] - p[i+3];
            s0 += d0 * d0; s1 += d1 * d1; s2 += d2 * d2; s3 += d3 * d3;
        }
        for(; i < end; i++){
            double d = c[i] - p[i];
            s0 += d * d;
        }
        if((s0 + s1) + (s2 + s3) >= limit) break;
    }
    return (s0 + s1) + (s2 + s3);
}

int kmeans::nearest_cluster(data *point){
    const std::vector<uint8_t> *features = point -> get_feature_vector();
    double min_dist = std::numeric_limits<double>::max();
    int best_cluster = 0;
    for(size_t j = 0; j < clusters.size(); j++){
        const std::vector<double> *centroid = clusters[j] -> centroid;
        double current_dist = squared_distance_limited(centroid -> data(), features -> data(),
                                                       std::min(centroid -> size(), features -> size()), min_dist);
        if(current_dist < min_dist){
            min_dist = current_dist;
            best_cluster = (int) j;
        }
    }
    return best_cluster;
}

void kmeans::train(){
    if(clusters.empty()){
        printf("Error: call init_clusters() before train().\n");
        exit(1);
    }
    std::vector<int> order = shuffled_indexes(training_data -> size());
    for(int index : order){
        if(used_indexes.find(index) != used_indexes.end()) continue;
        data *point = training_data -> at(index);
        clusters.at(nearest_cluster(point)) -> add_to_cluster(point);
        used_indexes.insert(index);
    }
}

double kmeans::euclidean_distance(std::vector<double> *centroid, data *point){
    const std::vector<uint8_t> *features = point -> get_feature_vector();
    return sqrt(squared_distance_limited(centroid -> data(), features -> data(),
                                         std::min(centroid -> size(), features -> size()),
                                         std::numeric_limits<double>::max()));
}

double kmeans::evaluate(std::vector<data *> *set){
    if(clusters.empty()){
        printf("Error: no clusters; call init_clusters() and train() first.\n");
        exit(1);
    }
    if(set -> empty()) return 0.0;
    double num_correct = 0.0;
    for(data *query_point : *set){
        int best_cluster = nearest_cluster(query_point);
        if(clusters.at(best_cluster) -> most_frequent_class == query_point -> get_label()) num_correct++;
    }
    return 100.0 * (num_correct / (double) set -> size());
}

double kmeans::validate(){
    return evaluate(validation_data);
}

double kmeans::test(){
    return evaluate(test_data);
}

// Exemplu: ./bin/kmeans [imagini-idx etichete-idx]
int main(int argc, char **argv){
    data_handler dh;
    dh.read_feature_vector(argc > 1 ? argv[1] : "../train-images-idx3-ubyte");
    dh.read_feature_labels(argc > 2 ? argv[2] : "../train-labels-idx1-ubyte");
    dh.split_data();
    dh.count_classes();

    double performance = 0.0;
    double best_performance = 0.0;
    int best_k = dh.get_class_counts();
    for(int k = dh.get_class_counts(); k < dh.get_training_data()->size()*0.1; k++){
        kmeans km(k);
        km.set_training_data(dh.get_training_data());
        km.set_test_data(dh.get_test_data());
        km.set_validation_data(dh.get_validation_data());

        km.init_clusters();
        km.train();
        performance = km.validate();
        printf("Current Performance @ K = %d: %.2f\n", k, performance);
        if(performance > best_performance){
            best_performance = performance;
            best_k = k;
        }
    }

    kmeans km(best_k);
    km.set_training_data(dh.get_training_data());
    km.set_test_data(dh.get_test_data());
    km.set_validation_data(dh.get_validation_data());

    km.init_clusters();
    km.train();
    performance = km.test();
    printf("Tested Performance @ K = %d: %.2f\n", best_k, performance);
    return 0;
}
