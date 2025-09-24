// macOS port of lab_6: Replaces WinAPI + WGL with GLFW on macOS.

#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>

#include "Painter.h"

// Globals required by Painter.h
float running_time = 0.0f;
float fig_scale = 1.0f;
Matrix cameraMatrix;

static GLFWwindow* g_window = nullptr;
static int g_width = 1000;
static int g_height = 700;

static bool g_leftMouseDown = false;
static double g_lastX = 0.0;
static double g_lastY = 0.0;

// Callbacks
static void error_callback(int, const char* description) {
    std::cerr << "GLFW error: " << description << std::endl;
}

static void framebuffer_size_callback(GLFWwindow*, int w, int h) {
    g_width = w;
    g_height = h;
    glViewport(0, 0, g_width, g_height);
}

static void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, GLFW_TRUE); break;
            case GLFW_KEY_W: changeRotateMatrix2(0, 1); break;
            case GLFW_KEY_S: changeRotateMatrix2(0, -1); break;
            case GLFW_KEY_A: changeRotateMatrix2(1, 0); break;
            case GLFW_KEY_D: changeRotateMatrix2(-1, 0); break;
            case GLFW_KEY_EQUAL: fig_scale += 0.1f; break; // '+'
            case GLFW_KEY_MINUS: fig_scale -= 0.1f; break; // '-'
            default: break;
        }
    }
}

static void mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            g_leftMouseDown = true;
            glfwGetCursorPos(window, &g_lastX, &g_lastY);
        } else if (action == GLFW_RELEASE) {
            g_leftMouseDown = false;
        }
    }
}

static void cursor_pos_callback(GLFWwindow*, double xpos, double ypos) {
    if (!g_leftMouseDown) return;
    int dx = static_cast<int>(xpos - g_lastX);
    int dy = static_cast<int>(ypos - g_lastY);
    changeRotateMatrix(dx, dy);
    g_lastX = xpos;
    g_lastY = ypos;
}

int main() {
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW" << std::endl;
        return -1;
    }

    // Request modern OpenGL context (macOS supports up to 4.1 core)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    g_window = glfwCreateWindow(g_width, g_height, "Lab 6 (macOS) - OpenGL", nullptr, nullptr);
    if (!g_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(g_window);
    glfwSwapInterval(1);

    // Setup callbacks
    glfwSetFramebufferSizeCallback(g_window, framebuffer_size_callback);
    glfwSetKeyCallback(g_window, key_callback);
    glfwSetMouseButtonCallback(g_window, mouse_button_callback);
    glfwSetCursorPosCallback(g_window, cursor_pos_callback);

    glViewport(0, 0, g_width, g_height);
    glClearColor(0.1f, 0.1f, 0.12f, 1.0f);

    // Initialize GL state and resources
    InitOpenGL();

    double start = glfwGetTime();

    while (!glfwWindowShouldClose(g_window)) {
        running_time = static_cast<float>(glfwGetTime() - start);

        Draw(g_width, g_height);

        glfwSwapBuffers(g_window);
        glfwPollEvents();
    }

    glfwDestroyWindow(g_window);
    glfwTerminate();
    return 0;
}


