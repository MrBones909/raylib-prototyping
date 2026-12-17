# Packages
export PKG_CONFIG_PATH=/usr/local/lib64/pkgconfig
PKGS = raylib

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++20 -g `pkg-config --cflags --static $(PKGS)`
LIBS = `pkg-config --libs --static $(PKGS)` -lX11

# Output directories
BIN_DIR = bin
OBJ_DIR = build

# Source files
SRC_DIR = src
SRC = $(wildcard src/**.cpp)

# Object files
OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRC))

# Output binary
BIN = $(BIN_DIR)/raylib-prototype

.PHONY: default all test clean bear

# Default target
default: clean $(BIN)

# Run all targets
all: clean $(BIN) test

# Link object files into final binary
$(BIN): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJ) -o $(BIN) $(LIBS)

# Compile each C file into an object file
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run test
test: $(BIN)
	./$(BIN)

# Clean build artifacts and configuration
clean:
	@rm -rf $(OBJ_DIR) $(BIN_DIR) compile_commands.json

# Make with bear configuration tool
bear:
	@if command -v bear >/dev/null 2>&1; then				 		\
		make clean && bear -- make;									\
	else															\
		echo "Bear clang configuration generator not installed." 	\
		      "Try installing it from your package manager or"	 	\
			  "GitHub: https://github.com/rizsotto/bear"; 		 	\
	fi
