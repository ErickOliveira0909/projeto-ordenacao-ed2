CXX      = g++
CXXFLAGS = -O2 -Wall -std=c++17 -Iinclude

BUILD_DIR = build
ALGO_DIR  = $(BUILD_DIR)/algoritmos
DATA_DIR  = data
CHART_DIR = charts

BASE_OBJS = $(BUILD_DIR)/geradores.o $(BUILD_DIR)/validador.o
ALGO_SRCS = $(wildcard src/algoritmos/*.cpp)
ALGO_OBJS = $(patsubst src/algoritmos/%.cpp,$(ALGO_DIR)/%.o,$(ALGO_SRCS))

.PHONY: all base test run graficos clean

all: $(BUILD_DIR)/experimento

base: $(BASE_OBJS)

$(BUILD_DIR) $(ALGO_DIR) $(DATA_DIR) $(CHART_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(ALGO_DIR)/%.o: src/algoritmos/%.cpp | $(ALGO_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/testes: $(BASE_OBJS) $(ALGO_OBJS) $(BUILD_DIR)/testes.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/experimento: $(BASE_OBJS) $(ALGO_OBJS) $(BUILD_DIR)/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(BUILD_DIR)/testes
	./$(BUILD_DIR)/testes

run: $(BUILD_DIR)/experimento | $(DATA_DIR)
	./$(BUILD_DIR)/experimento

graficos: | $(CHART_DIR)
	python3 scripts/gerar_graficos.py

clean:
	rm -rf $(BUILD_DIR)
