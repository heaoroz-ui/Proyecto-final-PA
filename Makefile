# Europa 1914 - Makefile
# Uso:
#   make          compila el juego (requiere raylib)
#   make run      compila y ejecuta el juego
#   make bench    compila y ejecuta el benchmark (NO requiere raylib)
#   make clean    borra la carpeta build/

CXX      := g++
CXXFLAGS := -std=c++17 -g -Wall -pthread -Iinclude
LDFLAGS  := -pthread
BUILD    := build

ifeq ($(OS),Windows_NT)
    LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
    EXE    := .exe
else ifeq ($(shell uname -s),Darwin)
    LDLIBS := -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    EXE    :=
else
    LDLIBS := -lraylib -lGL -lm -ldl -lrt -lX11
    EXE    :=
endif

GAME_TARGET  := $(BUILD)/Europa1914$(EXE)
BENCH_TARGET := $(BUILD)/benchmark$(EXE)

ALL_SRCS   := $(shell find src -name '*.cpp')
GAME_SRCS  := $(filter-out src/bench/%,$(ALL_SRCS))
# Nucleo del juego: todo lo que no dibuja ni usa la ventana
CORE_SRCS  := $(filter-out src/ui/% src/rendering/% src/controllers/% src/bench/% src/main.cpp,$(ALL_SRCS))
BENCH_SRCS := $(CORE_SRCS) src/bench/benchmark.cpp

GAME_OBJS  := $(GAME_SRCS:src/%.cpp=$(BUILD)/obj/%.o)
BENCH_OBJS := $(BENCH_SRCS:src/%.cpp=$(BUILD)/obj_bench/%.o)

all: $(GAME_TARGET)

# ---------- Juego ----------
$(GAME_TARGET): $(GAME_OBJS)
	$(CXX) $(LDFLAGS) $(GAME_OBJS) -o $@ $(LDLIBS)

$(BUILD)/obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(GAME_TARGET)
	./$(GAME_TARGET)

# ---------- Benchmark (usa third_party/raylib_shim en lugar de raylib) ----------
bench: $(BENCH_TARGET)
	./$(BENCH_TARGET)

$(BENCH_TARGET): $(BENCH_OBJS)
	$(CXX) $(LDFLAGS) $(BENCH_OBJS) -o $@

$(BUILD)/obj_bench/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -Ithird_party/raylib_shim -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(GAME_OBJS:.o=.d) $(BENCH_OBJS:.o=.d)
.PHONY: all run bench clean
