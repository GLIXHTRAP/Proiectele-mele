#!/bin/bash
# Utilizare: ./add_new_model.sh nume_model
# Creeaza NUME_MODEL/{include,src,Makefile} si nume_model.hpp / nume_model.cc.

if [[ -z "$1" ]]; then
    echo "Usage: $0 model_name"
    exit 1
fi

# implicit: directorul in care se afla scriptul
MNIST_ML_ROOT="${MNIST_ML_ROOT:-$(cd "$(dirname "$0")" && pwd)}"

dir=$(echo "$1" | tr a-z A-Z)
model_name_lower=$(echo "$1" | tr A-Z a-z)

mkdir -p "$MNIST_ML_ROOT/$dir/include" "$MNIST_ML_ROOT/$dir/src"
touch "$MNIST_ML_ROOT/$dir/Makefile"
touch "$MNIST_ML_ROOT/$dir/include/$model_name_lower.hpp"
touch "$MNIST_ML_ROOT/$dir/src/$model_name_lower.cc"
