CC = g++
SRC := $(MNIST_ML_ROOT)/KNN/src
CFLAGS := -std=c++11
INCLUDE_DIR := $(MNIST_ML_ROOT)/KNN/include/*

all : main

main : $(src)/kmeans.cc 
	$(CC) $(CFLAGS) $(src)/knn.cc -o main -L$(MNIST_ML_ROOT)/lib/ -I$(INCLUDE_DIR)\ -I$(MNIST_ML_ROOT)/include -ldata

clean:
	rm main