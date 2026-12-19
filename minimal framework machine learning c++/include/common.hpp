#ifndef COMMON_HPP
#define COMMON_HPP

#include "data.hpp"
#include <vector>

// Baza comuna pentru modelele (KNN, KMEANS, Network): tine pointeri catre
// seturile de date. Proprietarul datelor ramane data_handler.
class common_data{
    protected:
        std::vector <data *> * training_data;
        std::vector <data *> * test_data;
        std::vector <data *> * validation_data;

    public:
        common_data();
        virtual ~common_data();

        void set_training_data(std::vector<data *> *vect);
        void set_test_data(std::vector<data *> *vect);
        void set_validation_data(std::vector<data *> *vect);
};

#endif
