CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread -I./include
LDFLAGS = -pthread -lstdc++fs

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = tests

TARGET = $(BIN_DIR)/backup

SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/backup.cpp \
          $(SRC_DIR)/logger.cpp \
          $(SRC_DIR)/task_queue.cpp

OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

.PHONY: all
all: directories $(TARGET)

.PHONY: directories
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

$(TARGET): $(OBJECTS)
	@echo "Linking $@..."
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build successful!"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	@echo "Cleaning..."
	rm -rf $(OBJ_DIR) $(BIN_DIR) backup.log
	rm -rf $(TEST_DIR)/test_source $(TEST_DIR)/test_dest
	@echo "Clean complete!"

.PHONY: test-performance
test-performance: $(TARGET)
	@echo "========================================="
	@echo "Performance Test"
	@echo "========================================="
	@echo "Creating test data (1000 files, ~50MB)..."
	@bash $(TEST_DIR)/create_test_data.sh
	@echo ""
	@echo "Running single-threaded backup..."
	@time $(TARGET) -s $(TEST_DIR)/test_source -d $(TEST_DIR)/test_dest_1thread -t 1 -o
	@echo ""
	@echo "Running multi-threaded backup (4 threads)..."
	@rm -rf $(TEST_DIR)/test_dest_4threads
	@time $(TARGET) -s $(TEST_DIR)/test_source -d $(TEST_DIR)/test_dest_4threads -t 4 -o
	@echo ""
	@echo "Running multi-threaded backup (8 threads)..."
	@rm -rf $(TEST_DIR)/test_dest_8threads
	@time $(TARGET) -s $(TEST_DIR)/test_source -d $(TEST_DIR)/test_dest_8threads -t 8 -o
	@echo ""
	@echo "Performance test completed!"
	@echo "Expected: Multi-threaded should be 2-3x faster than single-threaded"

.PHONY: test-correctness
test-correctness: $(TARGET)
	@echo "========================================="
	@echo "Correctness Test"
	@echo "========================================="
	@bash $(TEST_DIR)/test_correctness.sh
	@echo "Correctness test completed!"
	@echo "Expected: All files copied, checksums match, incremental mode works"

.PHONY: test-incremental
test-incremental: $(TARGET)
	@echo "========================================="
	@echo "Incremental Backup Test"
	@echo "========================================="
	@bash $(TEST_DIR)/test_incremental.sh

.PHONY: test
test: test-correctness test-incremental test-performance

.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all               - Build the project (default)"
	@echo "  clean             - Remove build artifacts and test data"
	@echo "  test              - Run all tests"
	@echo "  test-correctness  - Test backup correctness"
	@echo "  test-incremental  - Test incremental backup mode"
	@echo "  test-performance  - Test multi-threading performance"
	@echo "  help              - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make"
	@echo "  make test"
	@echo "  make clean"
	@echo "  ./bin/backup -s /source -d /dest -t 4 -i"
