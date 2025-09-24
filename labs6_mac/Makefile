## Makefile for macOS version of lab_6 (OpenGL + GLFW + GLEW)

# Compiler and flags
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I. -I/Users/depparain/Downloads/РГЗ/lab_6_glsl -I/opt/homebrew/include -DGL_SILENCE_DEPRECATION
LDFLAGS = -framework OpenGL -L/opt/homebrew/lib -lglfw -lglew

# Source files
SOURCES = main.cpp
HEADERS = Matrix.h Painter.h Vertex.h
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = lab_6_mac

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



