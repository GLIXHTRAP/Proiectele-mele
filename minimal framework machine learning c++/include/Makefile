CC = g++
SRC := $(PWD)/src 
CFLAGS := -std=c++11 -g
INCLUDE_DIR := $(PWD)/include/

all: main
main: obj $(SRC)/network.cc obj/layer.o obj/neuron.o 
	$(CC) $(CFLAGS) $(SRC)/network.cc -o main -L$(MNIST_ML_ROOT)/lib/ --INCLUDE_DIR \-I$(MNIST_ML_ROOT)/include -ldata./obj/*.0

obj:
	if[ ! -d "./obj" ]; then mkdir obj; fi

obj/layer.o: $(SRC)/layer.cc
	$(CC) -c $(CFLAGS) $(SRC)/layer.cc -o obj/layer.o -I$INCLUDE(DIR)\ -I$(MNIST_ML_ROOT)/include

obj/neuron.0: $(SRC)/neuron.cc 
	$(CC) -c $(CFLAGS) $(SRC)/ neuron.cc -o obj/layer.o -I$(INCLUDE_DIR) \ -I$(MNIST_ML_ROOT)/include

clean:
	rm -r main obj
	