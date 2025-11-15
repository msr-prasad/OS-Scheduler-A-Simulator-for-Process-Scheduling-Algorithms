# Makefile for Enhanced CPU Scheduling Simulator
# For Windows (using g++)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = cpu_scheduler_enhanced
SOURCE = src/main.cpp

# Default target
all: $(TARGET)

# Compile the main program
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Clean compiled files
clean:
	del /Q *.exe 2>nul || true
	del /Q *.log 2>nul || true

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug version
debug: $(SOURCE)
	$(CXX) $(CXXFLAGS) -g -DDEBUG -o $(TARGET)_debug $(SOURCE)

# Help
help:
	@echo "Available targets:"
	@echo "  all     - Compile the enhanced program"
	@echo "  debug   - Compile with debug symbols"
	@echo "  clean   - Remove compiled files and logs"
	@echo "  run     - Compile and run the program"
	@echo "  help    - Show this help message"

.PHONY: all clean run debug help
