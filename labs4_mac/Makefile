# Makefile for macOS version of lab_4_affine_3d_simple_cube

# Compiler and flags
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I/opt/homebrew/include -DGL_SILENCE_DEPRECATION
LDFLAGS = -framework OpenGL -L/opt/homebrew/lib -lglfw -lglew

# Source files
SOURCES = main.cpp
HEADERS = Frame.h Matrix.h Vector.h Painter.h
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = lab_4_mac

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compile source files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Install dependencies (requires Homebrew)
install-deps:
	brew install glfw glew

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean install-deps run
