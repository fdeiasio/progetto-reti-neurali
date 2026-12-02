CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -I./src -I./raylib/include -MMD -MP
LIBS     = ./raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

# Only src/render uses raylib, so training links without it
RENDER_OBJ := $(patsubst %.cpp,build/%.o,$(wildcard src/render/*.cpp))
CORE_OBJ   := $(patsubst %.cpp,build/%.o,$(wildcard src/game/*.cpp src/rl/*.cpp src/rl/*/*.cpp))
APP_OBJ    := $(patsubst %.cpp,build/%.o,$(wildcard app/*.cpp))

all: bin/game bin/watch bin/train bin/eval

# One object per .cpp; the .d files make a header change rebuild only what includes it
build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

bin/game bin/watch: bin/%: build/app/%.o $(CORE_OBJ) $(RENDER_OBJ)
	@mkdir -p bin
	$(CXX) $^ -o $@ $(LIBS)

bin/train bin/eval: bin/%: build/app/%.o $(CORE_OBJ)
	@mkdir -p bin
	$(CXX) $^ -o $@

run: bin/game
	./bin/game

# make train dq / make eval dq: the words after the app name are passed to it (default: q)
APPS := train eval watch
ifneq ($(filter $(APPS),$(MAKECMDGOALS)),)
APP_ARGS := $(filter-out $(APPS),$(MAKECMDGOALS))
ARGS     := $(or $(APP_ARGS),q)
$(APP_ARGS):;@:
endif

train: bin/train
	./bin/train $(ARGS)

eval: bin/eval
	./bin/eval $(ARGS)

watch: bin/watch
	./bin/watch $(ARGS)

clean:
	rm -rf bin build

-include $(CORE_OBJ:.o=.d) $(RENDER_OBJ:.o=.d) $(APP_OBJ:.o=.d)

.PHONY: all run train eval watch clean
