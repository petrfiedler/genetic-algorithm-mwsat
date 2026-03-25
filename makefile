# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic -g -O2 -std=c++17

# Directories
TARGET = solver
OBJECT_DIR = bin
SOURCE_DIR = src

# File lists
HEADERS := $(wildcard $(SOURCE_DIR)/*.h)      # Finds all header files
SOURCES := $(wildcard $(SOURCE_DIR)/*.cpp)   # Finds all source files
OBJECTS := $(patsubst $(SOURCE_DIR)/%.cpp, $(OBJECT_DIR)/%.o, $(SOURCES)) # Maps source files to object files
DEPENDENCIES := $(OBJECTS:%.o=%.d)           # Dependency files for each object file

# Default target
.PHONY: all
all: $(TARGET)

# Build the final executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Compile source files into object files
$(OBJECT_DIR)/%.o: $(SOURCE_DIR)/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -c $< -o $@

# Clean build artifacts
.PHONY: clean
clean:
	rm -rf $(OBJECT_DIR) $(TARGET)

# Include dependency files for incremental builds
-include $(DEPENDENCIES)
