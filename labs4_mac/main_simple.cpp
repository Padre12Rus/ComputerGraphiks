// main_simple.cpp - Simplified version with single centered object

#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>
#include <sstream>
#include "Frame.h"
#include "Painter.h"

// Global variables
GLFWwindow* window;
float legWidth = 0.1f;
float zoomScale = 1.0f;
float rotationX = 0.0f;
float rotationY = 0.0f;
bool isRightMouseButtonDown = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;
DisplayMode currentDisplayMode = WIREFRAME_AND_FACES;
ProjectionType currentProjection = CENTRAL;

// Window dimensions
int windowWidth = 800;
int windowHeight = 600;

// OpenGL texture for rendering
GLuint textureID;
unsigned char* pixelData = nullptr;

// Callback functions
void error_callback(int, const char* description) {
    std::cerr << "Error: " << description << std::endl;
}

void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
            case GLFW_KEY_F8:
                currentProjection = static_cast<ProjectionType>((currentProjection + 1) % 5);
                break;
            case GLFW_KEY_EQUAL: // Key '+'
                zoomScale += 0.1f;
                break;
            case GLFW_KEY_MINUS: // Key '-'
                zoomScale = std::max(0.1f, zoomScale - 0.1f);
                break;
            case GLFW_KEY_F4:
                currentDisplayMode = static_cast<DisplayMode>((currentDisplayMode + 1) % 3);
                break;
        }
    }
}

void mouse_button_callback(GLFWwindow*, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            isRightMouseButtonDown = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        } else if (action == GLFW_RELEASE) {
            isRightMouseButtonDown = false;
        }
    }
}

void cursor_position_callback(GLFWwindow*, double xpos, double ypos) {
    if (isRightMouseButtonDown) {
        const float rotationSpeed = 0.005f;
        
        double deltaX = xpos - lastMouseX;
        double deltaY = ypos - lastMouseY;
        
        rotationX += deltaY * rotationSpeed;
        rotationY += deltaX * rotationSpeed;
        
        lastMouseX = xpos;
        lastMouseY = ypos;
    }
}

void scroll_callback(GLFWwindow*, double, double yoffset) {
    if (yoffset > 0) {
        legWidth += 0.05f;
    } else if (legWidth > 0.05f) {
        legWidth -= 0.05f;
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

// Simplified drawing function that draws a single centered object
void drawSimpleObject(Frame& frame) {
    // Create a simple cube in the center of the screen
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    int size = 100;
    
    // Draw a simple red rectangle as a test
    for (int y = centerY - size/2; y < centerY + size/2; y++) {
        for (int x = centerX - size/2; x < centerX + size/2; x++) {
            if (x >= 0 && x < windowWidth && y >= 0 && y < windowHeight) {
                frame.SetPixel(x, y, COLOR(255, 0, 0)); // Red
            }
        }
    }
    
    // Draw some simple lines
    frame.DrawLine(centerX - size, centerY - size, centerX + size, centerY - size, COLOR(0, 255, 0));
    frame.DrawLine(centerX + size, centerY - size, centerX + size, centerY + size, COLOR(0, 255, 0));
    frame.DrawLine(centerX + size, centerY + size, centerX - size, centerY + size, COLOR(0, 255, 0));
    frame.DrawLine(centerX - size, centerY + size, centerX - size, centerY - size, COLOR(0, 255, 0));
    
    // Draw a triangle
    frame.Triangle(centerX, centerY - size/2, 0, 
                   centerX - size/2, centerY + size/2, 0, 
                   centerX + size/2, centerY + size/2, 0, 
                   COLOR(0, 0, 255));
}

void render() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Create frame buffer
    Frame frame(windowWidth, windowHeight);
    
    // Draw simple test objects
    drawSimpleObject(frame);
    
    // Also try to draw the original 3D object in the center
    Painter painter;
    painter.Draw(frame, legWidth, zoomScale, rotationX, rotationY);
    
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
    
    // Display info
    std::cout << "Rendering... Projection: " << currentProjection 
              << ", Display: " << currentDisplayMode 
              << ", Zoom: " << zoomScale << std::endl;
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
                             "Simple Test - Lab 4 (macOS)", 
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
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);
    
    // Enable VSync
    glfwSwapInterval(1);
    
    // Set up OpenGL
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    
    // Setup texture-based rendering
    setupOpenGL();
    
    std::cout << "Simple test program started. Controls:" << std::endl;
    std::cout << "- ESC: Exit" << std::endl;
    std::cout << "- F4: Change display mode" << std::endl;
    std::cout << "- F8: Change projection" << std::endl;
    std::cout << "- +/-: Zoom" << std::endl;
    std::cout << "- Right mouse + drag: Rotate" << std::endl;
    std::cout << "- Mouse wheel: Change leg width" << std::endl;
    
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
