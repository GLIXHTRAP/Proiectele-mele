# Rulati `make` din acest director (cel care contine Makefile-ul).
#   make            -> lib/libdata.so + bin/network, bin/knn, bin/kmeans
#   make network    -> doar reteaua neuronala (iris/CSV)
#   make network MNIST=1   -> reteaua neuronala pe MNIST
#   make clean
# Executabilele se ruleaza din bin/ (caile implicite catre date sunt "../...").

CXX      := g++
CXXFLAGS := -std=c++11 -g -O2 -Wall -Wextra -MMD -MP
INCLUDES := -Iinclude
RPATH    := -Wl,-rpath,'$$ORIGIN/../lib'

LIB      := lib/libdata.so
LIB_OBJS := obj/data_handler.o obj/data.o obj/common.o

NET_FLAGS :=
ifdef MNIST
NET_FLAGS += -DMNIST
endif

.PHONY: all lib network knn kmeans clean

all: network knn kmeans

lib: $(LIB)
network: bin/network
knn: bin/knn
kmeans: bin/kmeans

obj lib bin:
	mkdir -p $@

# biblioteca comuna (date + clasa de baza common_data)
obj/%.o: src/%.cc | obj
	$(CXX) $(CXXFLAGS) -fPIC $(INCLUDES) -c $< -o $@

$(LIB): $(LIB_OBJS) | lib
	$(CXX) -shared -o $@ $^

# retea neuronala
obj/layer.o: src/layer.cc | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

obj/neuron.o: src/neuron.cc | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

obj/network.o: src/network.cc | obj
	$(CXX) $(CXXFLAGS) $(NET_FLAGS) $(INCLUDES) -c $< -o $@

bin/network: obj/network.o obj/layer.o obj/neuron.o $(LIB) | bin
	$(CXX) -o $@ obj/network.o obj/layer.o obj/neuron.o -Llib -ldata $(RPATH)

# KNN
obj/knn.o: KNN/src/knn.cc | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -IKNN/include -c $< -o $@

bin/knn: obj/knn.o $(LIB) | bin
	$(CXX) -o $@ obj/knn.o -Llib -ldata $(RPATH)

# KMEANS
obj/kmeans.o: KMEANS/src/kmeans.cc | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -IKMEANS/include -c $< -o $@

bin/kmeans: obj/kmeans.o $(LIB) | bin
	$(CXX) -o $@ obj/kmeans.o -Llib -ldata $(RPATH)

clean:
	rm -rf obj lib bin

-include $(wildcard obj/*.d)
