# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I./src

# Directories
SRC_DIR = src
BUILD_DIR = build
RESULTS_DIR = results
RESULTS_VIZ_DIR = results/visualizations
RESULTS_TABLE_DIR = results/tables

# Target executable
TARGET = social_network

# Source files
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/core/Graph.cpp \
          $(SRC_DIR)/algorithms/CoreAlgorithms.cpp \
          $(SRC_DIR)/algorithms/LabelPropagation.cpp \
          $(SRC_DIR)/algorithms/HITS.cpp \
          $(SRC_DIR)/algorithms/KTruss.cpp \
          $(SRC_DIR)/algorithms/EgoNet.cpp \
          $(SRC_DIR)/algorithms/EgoNetAblation.cpp \
          $(SRC_DIR)/algorithms/ChineseWhispers.cpp \
          $(SRC_DIR)/algorithms/CliquePercolation.cpp \
          $(SRC_DIR)/bonus/PageRank.cpp \
		  $(SRC_DIR)/bonus/Recommender.cpp \
		  $(SRC_DIR)/bonus/Centrality.cpp \
          $(SRC_DIR)/viz/Visualizer.cpp \
          $(SRC_DIR)/evaluation/Metrics.cpp \
		  $(SRC_DIR)/algorithms/ChineseWhispersAblation.cpp 

# Object files
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/core
	@mkdir -p $(BUILD_DIR)/algorithms
	@mkdir -p $(BUILD_DIR)/bonus
	@mkdir -p $(BUILD_DIR)/viz
	@mkdir -p $(BUILD_DIR)/evaluation
	@mkdir -p $(RESULTS_DIR)
	@mkdir -p $(RESULTS_VIZ_DIR)
	@mkdir -p $(RESULTS_TABLE_DIR)

# Link the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "✓ Build successful! Run with: ./$(TARGET)"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(BUILD_DIR) $(TARGET)
	@echo "✓ Cleaned build files"

# Clean results
clean-results:
	rm -rf $(RESULTS_DIR)/*
	@echo "✓ Cleaned results"

# Clean everything
clean-all: clean clean-results
	@echo "✓ Cleaned everything"

# Run tests
test: $(TARGET)
	@echo "Running basic tests..."
	./$(TARGET) random 20 0.3
	./$(TARGET) scalefree 30 2

# Run ablation study on karate dataset
ablation-karate: $(TARGET)
	./$(TARGET) egonet_ablation datasets/karate.txt 5

# Run ablation study on all datasets
ablation-all: $(TARGET)
	@echo "Running ablation studies on all datasets..."
	./$(TARGET) egonet_ablation datasets/karate.txt 5
	@echo "\n"
	./$(TARGET) egonet_ablation datasets/dolphins.txt 5
	@echo "\n"
	./$(TARGET) egonet_ablation datasets/football.txt 5

# Help
help:
	@echo "Available targets:"
	@echo "  make              - Build the project"
	@echo "  make clean        - Remove build files"
	@echo "  make clean-results - Remove result files"
	@echo "  make clean-all    - Remove all generated files"
	@echo "  make test         - Run basic tests"
	@echo "  make ablation-karate - Run ablation study on karate dataset"
	@echo "  make ablation-all - Run ablation studies on all datasets"
	@echo "  make help         - Show this help message"

.PHONY: all directories clean clean-results clean-all test ablation-karate ablation-all help
