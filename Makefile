CXX     = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I./include -I./raylib/include
LIBS    = ./raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

all: bin/game bin/watch

bin/game: app/game.cpp src/rendering.cpp src/core.cpp src/rng.cpp src/tilecoder.cpp src/agent.cpp $(wildcard include/*.hpp)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LIBS)

run: bin/game
	./bin/game

bin/train: app/train.cpp src/core.cpp src/rng.cpp src/tilecoder.cpp src/agent.cpp $(wildcard include/*.hpp)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

bin/watch: app/watch.cpp src/rendering.cpp src/core.cpp src/rng.cpp src/tilecoder.cpp src/agent.cpp $(wildcard include/*.hpp)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LIBS)

train: bin/train
	./bin/train

watch: bin/watch
	./bin/watch

clean:
	rm -rf bin

.PHONY: all run train watch clean
