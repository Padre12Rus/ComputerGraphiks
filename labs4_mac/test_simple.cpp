// test_simple.cpp - Simple test to verify rendering works

#include <GLFW/glfw3.h>
#include <iostream>
#include "Frame.h"

// Global variables
GLFWwindow* window;
int windowWidth = 800;
int windowHeight = 600;
GLuint textureID;
unsigned char* pixelData = nullptr;

void error_callback(int, const char* description) {
    std::cerr << "Error: " << description << std::endl;
}

void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void setupOpenGL() {
    // Create texture
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // Allocate pixel data
    pixelData = new unsigned char[windowWidth * windowHeight * 3];
}

void render() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Create frame buffer
    Frame frame(windowWidth, windowHeight);
    
    // Draw simple test shapes
    // Draw a red square in the center
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    int size = 100;
    
    for (int y = centerY - size/2; y < centerY + size/2; y++) {
        for (int x = centerX - size/2; x < centerX + size/2; x++) {
            if (x >= 0 && x < windowWidth && y >= 0 && y < windowHeight) {
                frame.SetPixel(x, y, COLOR(255, 0, 0)); // Red
            }
        }
    }
    
    // Draw a blue triangle
    frame.Triangle(100, 100, 0, 200, 100, 0, 150, 200, 0, COLOR(0, 0, 255));
    
    // Draw a green line
    frame.DrawLine(50, 50, 300, 300, COLOR(0, 255, 0));
    
    std::cout << "Rendering test shapes..." << std::endl;
    
    // Copy frame data to pixel array
    unsigned char* frameData = frame.GetPixelData();
    for (int i = 0; i < windowWidth * windowHeight * 3; i++) {
        pixelData[i] = frameData[i];
    }
    
    // Update texture with new data
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, pixelData);
    
    // Render texture as a quad
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, -1.0f); // Bottom-left
    glTexCoord2f(1.0f, 1.0f); glVertex2f( 1.0f, -1.0f); // Bottom-right
    glTexCoord2f(1.0f, 0.0f); glVertex2f( 1.0f,  1.0f); // Top-right
    glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f,  1.0f); // Top-left
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
}

int main() {
    // Set error callback
    glfwSetErrorCallback(error_callback);
    
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    // Create window
    window = glfwCreateWindow(windowWidth, windowHeight, 
                             "Test Simple Rendering", 
                             NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    // Make the OpenGL context current
    glfwMakeContextCurrent(window);
    
    // Set callbacks
    glfwSetKeyCallback(window, key_callback);
    
    // Enable VSync
    glfwSwapInterval(1);
    
    // Set up OpenGL
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    
    // Setup texture-based rendering
    setupOpenGL();
    
    std::cout << "Test program started. Press ESC to exit." << std::endl;
    
    // Main loop
    while (!glfwWindowShouldClose(window)) {
        render();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Cleanup
    if (pixelData) {
        delete[] pixelData;
    }
    glDeleteTextures(1, &textureID);
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}
