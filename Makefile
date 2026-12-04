CXX = g++

# -fno-finite-math-only: without it Adam's sqrt turns denormals into NaN
OPTFLAGS  = -O3 -march=native -ffast-math -fno-finite-math-only
DBGFLAGS  = -g -fno-omit-frame-pointer
WARNFLAGS = -Wall -Wextra -Wpedantic -Werror
CXXFLAGS  = -std=c++17 $(OPTFLAGS) $(DBGFLAGS) $(WARNFLAGS) -I./src -I./raylib/include -MMD -MP
LIBS      = ./raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11

obj = $(patsubst %.cpp,build/%.o,$(wildcard $(1)))

CORE_OBJ   := $(call obj,src/game/*.cpp src/rl/*.cpp src/rl/*/*.cpp)
RENDER_OBJ := $(call obj,src/render/*.cpp)
APP_OBJ    := $(call obj,app/*.cpp)

# ========================== BUILD ========================
all: bin/game bin/watch bin/train bin/eval

build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

bin/game bin/watch: bin/%: build/app/%.o $(CORE_OBJ) $(RENDER_OBJ)
	@mkdir -p $(@D)
	$(CXX) $^ -o $@ $(LIBS)

bin/train bin/eval: bin/%: build/app/%.o $(CORE_OBJ)
	@mkdir -p $(@D)
	$(CXX) $^ -o $@

-include $(CORE_OBJ:.o=.d) $(RENDER_OBJ:.o=.d) $(APP_OBJ:.o=.d)

# ========================== RUN ==========================
# make train dq: words after the app name are its arguments (default: q)
AGENT_APPS := train eval watch perf
ifneq ($(filter $(AGENT_APPS),$(MAKECMDGOALS)),)
ARGS := $(filter-out $(AGENT_APPS),$(MAKECMDGOALS))
$(ARGS):;@:
ARGS := $(or $(ARGS),q)
endif

game train eval watch: %: bin/%
	./bin/$@ $(ARGS)

perf: bin/train
	@mkdir -p perf/$(ARGS)
	perf record -g -o perf/$(ARGS)/perf.data ./bin/train $(ARGS)
	perf report --no-children -i perf/$(ARGS)/perf.data

clean:
	rm -rf bin build perf

.PHONY: all game train eval watch perf clean
