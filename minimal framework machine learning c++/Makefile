# Rulati `make` din acest director (cel care contine Makefile-ul).
#   make            -> lib/libdata.so + bin/network, bin/knn, bin/kmeans
#   make libdata    -> doar biblioteca
#   make network    -> doar reteaua neuronala (iris/CSV)
#   make network MNIST=1   -> reteaua neuronala pe MNIST
#   make OPENMP=0 / make NATIVE=1   (vezi mai jos)
#   make clean
# Executabilele se ruleaza din bin/ (caile implicite catre date sunt "../...").

CXX      := g++
CXXFLAGS := -std=c++11 -g -O3 -Wall -Wextra -MMD -MP
LDFLAGS  :=
INCLUDES := -Iinclude
RPATH    := -Wl,-rpath,'$$ORIGIN/../lib'

LIB      := lib/libdata.so
LIB_OBJS := obj/data_handler.o obj/data.o obj/common.o

# make OPENMP=0 -> fara paralelizare; make NATIVE=1 -> -march=native (rapid, dar
# binarul ruleaza doar pe procesoare similare cu cel de compilare)
ifneq ($(OPENMP),0)
CXXFLAGS += -fopenmp
LDFLAGS  += -fopenmp
else
CXXFLAGS += -Wno-unknown-pragmas
endif
ifeq ($(NATIVE),1)
CXXFLAGS += -march=native
endif

NET_FLAGS :=
ifdef MNIST
NET_FLAGS += -DMNIST
endif

.PHONY: all libdata network knn kmeans clean FORCE

all: network knn kmeans

libdata: $(LIB)
network: bin/network
knn: bin/knn
kmeans: bin/kmeans

obj lib bin:
	mkdir -p $@

# Retine flag-urile de compilare: daca se schimba (MNIST=1, OPENMP=0, NATIVE=1),
# stamp-ul se rescrie si toate obiectele se recompileaza.
obj/build.flags: FORCE | obj
	@echo '$(CXX) $(CXXFLAGS) $(NET_FLAGS)' | cmp -s - $@ || echo '$(CXX) $(CXXFLAGS) $(NET_FLAGS)' > $@

FORCE:

# biblioteca comuna (date + clasa de baza common_data)
obj/%.o: src/%.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) -fPIC $(INCLUDES) -c $< -o $@

$(LIB): $(LIB_OBJS) | lib
	$(CXX) -shared -o $@ $^

# retea neuronala
obj/layer.o: src/layer.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

obj/neuron.o: src/neuron.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

obj/network.o: src/network.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) $(NET_FLAGS) $(INCLUDES) -c $< -o $@

bin/network: obj/network.o obj/layer.o obj/neuron.o $(LIB) | bin
	$(CXX) -o $@ obj/network.o obj/layer.o obj/neuron.o -Llib -ldata $(LDFLAGS) $(RPATH)

# KNN
obj/knn.o: KNN/src/knn.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -IKNN/include -c $< -o $@

bin/knn: obj/knn.o $(LIB) | bin
	$(CXX) -o $@ obj/knn.o -Llib -ldata $(LDFLAGS) $(RPATH)

# KMEANS
obj/kmeans.o: KMEANS/src/kmeans.cc obj/build.flags | obj
	$(CXX) $(CXXFLAGS) $(INCLUDES) -IKMEANS/include -c $< -o $@

bin/kmeans: obj/kmeans.o $(LIB) | bin
	$(CXX) -o $@ obj/kmeans.o -Llib -ldata $(LDFLAGS) $(RPATH)

clean:
	rm -rf obj lib bin

-include $(wildcard obj/*.d)
