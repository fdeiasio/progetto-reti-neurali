CXX     = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I./include -I./raylib/include
LIBS    = ./raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

all: bin/game bin/viewsom

bin/game: app/game.cpp src/rendering.cpp src/core.cpp src/som.cpp src/rng.cpp $(wildcard include/*.hpp)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LIBS)

bin/viewsom: app/viewsom.cpp $(wildcard include/*.hpp)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LIBS)

run: bin/game
	./bin/game

train:
	@echo "train: not implemented yet"

clean:
	rm -rf bin

.PHONY: all run train clean
