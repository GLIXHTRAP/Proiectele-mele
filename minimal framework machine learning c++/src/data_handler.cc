#include "data_handler.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>

data_handler::data_handler()
    : num_classes(0), feature_vector_size(0),
      train_set_percent(0.1), test_set_percent(0.075), validation_set_percent(0.005){
    data_array = new std::vector<data *>;
    training_data = new std::vector<data *>;
    test_data = new std::vector<data *>;
    validation_data = new std::vector<data *>;
}

// data_handler detine toate obiectele data; training/test/validation doar
// pointeaza in data_array, deci se sterg o singura data.
data_handler::~data_handler(){
    for(data *d : *data_array) delete d;
    delete data_array;
    delete training_data;
    delete test_data;
    delete validation_data;
}

// Numarul de trasaturi: vectorul uint8 (MNIST) daca exista, altfel cel double (CSV).
static size_t feature_count(data *d){
    if(d -> get_feature_vector_size() > 0) return d -> get_feature_vector_size();
    return d -> get_double_feature_vector_size();
}

static double feature_at(data *d, size_t j){
    if(d -> get_feature_vector_size() > 0) return (double) d -> get_feature_vector() -> at(j);
    return d -> get_double_feature_vector() -> at(j);
}

// Min-max normalizare per trasatura; rezultatul ajunge in double_feature_vector.
void data_handler::normalize(){
    if(data_array -> empty()) return;

    size_t n = feature_count(data_array -> at(0));
    std::vector<double> mins(n), maxs(n);
    for(size_t j = 0; j < n; j++){
        mins[j] = maxs[j] = feature_at(data_array -> at(0), j);
    }

    for(size_t i = 1; i < data_array -> size(); i++){
        data *d = data_array -> at(i);
        if(feature_count(d) != n){
            printf("Error: inconsistent feature vector size at example %zu.\n", i);
            exit(1);
        }
        for(size_t j = 0; j < n; j++){
            double value = feature_at(d, j);
            if(value < mins[j]) mins[j] = value;
            if(value > maxs[j]) maxs[j] = value;
        }
    }

    for(data *d : *data_array){
        std::vector<double> *normalized = new std::vector<double>();
        normalized -> reserve(n);
        for(size_t j = 0; j < n; j++){
            double range = maxs[j] - mins[j];
            if(range == 0) normalized -> push_back(0.0);
            else normalized -> push_back((feature_at(d, j) - mins[j]) / range);
        }
        d -> set_double_feature_vector(normalized);
    }
    feature_vector_size = (int) n;
}

void data_handler::read_csv(std::string path, std::string delimiter){
    num_classes = 0;
    classMap.clear();
    std::ifstream data_file(path.c_str());
    if(!data_file){
        printf("Couldn't find file %s.\n", path.c_str());
        exit(1);
    }

    std::string line;
    while(std::getline(data_file, line)){
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(line.length() == 0) continue;

        data *d = new data();
        size_t position = 0;
        while((position = line.find(delimiter)) != std::string::npos){
            std::string token = line.substr(0, position);
            d -> append_to_feature_vector(std::stod(token));
            line.erase(0, position + delimiter.length());
        }

        // ce a ramas dupa ultimul delimitator este eticheta clasei
        if(classMap.find(line) == classMap.end()){
            classMap[line] = num_classes;
            num_classes++;
        }
        d -> set_label((uint8_t) classMap[line]);
        d -> set_enumerated_label(classMap[line]);
        data_array -> push_back(d);
    }

    if(data_array -> empty()){
        printf("No data read from %s.\n", path.c_str());
        exit(1);
    }
    for(data *d : *data_array) d -> set_class_vector(num_classes);
    feature_vector_size = data_array -> at(0) -> get_double_feature_vector_size();
    printf("Successfully read %zu examples, %d classes.\n", data_array -> size(), num_classes);
}

void data_handler::read_feature_vector(std::string path){
    uint32_t header[4] = {0, 0, 0, 0}; //|MAGIC|NUM IMAGES|ROWSIZE|COLSIZE
    unsigned char bytes[4];
    FILE *f = fopen(path.c_str(), "rb");
    if(!f){
        printf("Couldn't find file.\n");
        exit(1);
    }

    for(int i = 0; i < 4; i++){
        if(fread(bytes, sizeof(bytes), 1, f) != 1){
            printf("Error Reading Input File Header.\n");
            exit(1);
        }
        header[i] = convert_to_little_endian(bytes);
    }
    printf("Done getting Input File Header.\n");
    uint32_t image_size = header[2] * header[3];

    for(uint32_t i = 0; i < header[1]; i++){
        data *d = new data();
        uint8_t element[1];
        for(uint32_t j = 0; j < image_size; j++){
            if(fread(element, sizeof(element), 1, f) == 1){
                d -> append_to_feature_vector(element[0]);
            }
            else{
                printf("Error Reading from File.\n");
                exit(1);
            }
        }
        data_array -> push_back(d);
    }
    fclose(f);
    feature_vector_size = (int) image_size;
    printf("Successfully read and stored %zu feature vectors.\n", data_array -> size());
}

void data_handler::read_feature_labels(std::string path){
    uint32_t header[2] = {0, 0}; //|MAGIC|NUM LABELS
    unsigned char bytes[4];      // fiecare intreg din header are 4 octeti
    FILE *f = fopen(path.c_str(), "rb");
    if(!f){
        printf("Couldn't find file.\n");
        exit(1);
    }

    for(int i = 0; i < 2; i++){
        if(fread(bytes, sizeof(bytes), 1, f) != 1){
            printf("Error Reading Label File Header.\n");
            exit(1);
        }
        header[i] = convert_to_little_endian(bytes);
    }
    printf("Done getting Label File Header.\n");

    if(header[1] > data_array -> size()){
        printf("Error: %u labels but only %zu feature vectors read.\n", header[1], data_array -> size());
        exit(1);
    }

    for(uint32_t i = 0; i < header[1]; i++){
        uint8_t element[1];
        if(fread(element, sizeof(element), 1, f) == 1){
            data_array -> at(i) -> set_label(element[0]);
        }
        else{
            printf("Error Reading from File.\n");
            exit(1);
        }
    }
    fclose(f);
    printf("Successfully read and stored %u labels.\n", header[1]);
}

void data_handler::set_split_percents(double train, double test, double validation){
    if(train < 0 || test < 0 || validation < 0 || train + test + validation > 1.0 + 1e-9){
        printf("Error: invalid split percents (must be >= 0 and sum to at most 1).\n");
        exit(1);
    }
    train_set_percent = train;
    test_set_percent = test;
    validation_set_percent = validation;
}

void data_handler::split_data(){
    training_data -> clear();
    test_data -> clear();
    validation_data -> clear();

    size_t total = data_array -> size();
    if(total == 0){
        printf("No data to split.\n");
        return;
    }

    size_t train_size = (size_t)(total * train_set_percent);
    size_t test_size = (size_t)(total * test_set_percent);
    size_t validation_size = (size_t)(total * validation_set_percent);

    // amestec aleator al indecsilor; fiecare exemplu ajunge cel mult intr-un set
    std::vector<size_t> indexes(total);
    std::iota(indexes.begin(), indexes.end(), 0);
    std::mt19937 rng(42);
    std::shuffle(indexes.begin(), indexes.end(), rng);

    size_t pos = 0;
    for(size_t i = 0; i < train_size; i++) training_data -> push_back(data_array -> at(indexes[pos++]));
    for(size_t i = 0; i < test_size; i++) test_data -> push_back(data_array -> at(indexes[pos++]));
    for(size_t i = 0; i < validation_size; i++) validation_data -> push_back(data_array -> at(indexes[pos++]));

    printf("Training Data Size: %zu.\n", training_data -> size());
    printf("Test Data Size: %zu.\n", test_data -> size());
    printf("Validation Data Size: %zu.\n", validation_data -> size());
}

void data_handler::count_classes(){
    class_map.clear();
    int count = 0;

    for(data *d : *data_array){
        uint8_t label = d -> get_label();
        if(class_map.find(label) == class_map.end()){
            class_map[label] = count;
            count++;
        }
        // eticheta enumerata trebuie setata pentru FIECARE exemplu, nu doar
        // pentru prima aparitie a clasei
        d -> set_enumerated_label(class_map[label]);
    }

    num_classes = count;
    for(data *d : *data_array) d -> set_class_vector(num_classes);
    printf("Successfully Extracted %d Unique Classes.\n", num_classes);
}

uint32_t data_handler::convert_to_little_endian(const unsigned char* bytes){
    return ((uint32_t) bytes[0] << 24) | ((uint32_t) bytes[1] << 16) |
           ((uint32_t) bytes[2] << 8)  |  (uint32_t) bytes[3];
}

int data_handler::get_class_counts(){
    return num_classes;
}

std::vector <data *> *data_handler::get_training_data(){
    return training_data;
}
std::vector <data *> *data_handler::get_test_data(){
    return test_data;
}
std::vector <data *> *data_handler::get_validation_data(){
    return validation_data;
}
