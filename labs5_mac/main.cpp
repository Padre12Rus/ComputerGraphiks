// main.cpp — macOS-версия ЛР5. Отрисовка на CPU в буфер `Frame`, вывод через OpenGL-текстуру.

#include <GLFW/glfw3.h>
#include <iostream>
#include <sstream>
#include "Frame.h"
#include "Painter.h"

// Globals similar to Lab 5 Win version
GLFWwindow* window;
float legWidth = 0.1f;
float zoomScale = 1.0f;
float rotationX = 0.0f;
float rotationY = 0.0f;
bool isRightMouseButtonDown = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;
ProjectionType currentProjection = CENTRAL;
unsigned char globalAlpha = 255;
bool useChecker = true;
PatternType currentPattern = PATTERN_CHECKER;
bool useZBuffer = false; // Lab 5 requires painter's sort; z-buffer disabled by default
float translateZ = -8.0f;

int windowWidth = 800;
int windowHeight = 600;
GLuint textureID;
unsigned char* pixelData = nullptr;

// error_callback — обработчик ошибок GLFW
// Параметры: код ошибки и C-строка с описанием.
// Действие: печатает сообщение об ошибке в stderr.
void error_callback(int, const char* description) { std::cerr << "Error: " << description << std::endl; }

// key_callback — обработчик нажатий клавиш
// ESC — выход
// F8 — смена проекции (центральная/ортографическая)
// F4 — переключение паттерна заливки (шахматы → горошек → полосы → выкл)
// + / - — масштаб
// N / M — увеличить/уменьшить прозрачность
// Повтор нажатия (GLFW_REPEAT) также учитывается
void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_F8:
            currentProjection = static_cast<ProjectionType>((currentProjection + 1) % 2);
            break;
        case GLFW_KEY_EQUAL: // '+'
            zoomScale += 0.1f;
            break;
        case GLFW_KEY_MINUS: // '-'
            zoomScale = std::max(0.1f, zoomScale - 0.1f);
            break;
        case GLFW_KEY_N: // increase alpha
            if (globalAlpha < 255) globalAlpha = (unsigned char)std::min(255, (int)globalAlpha + 5);
            break;
        case GLFW_KEY_M: // decrease alpha
            if (globalAlpha > 0) globalAlpha = (unsigned char)std::max(0, (int)globalAlpha - 5);
            break;
        case GLFW_KEY_F4: { // cycle pattern
            int next = (int)currentPattern + 1;
            if (next > (int)PATTERN_STRIPES) next = (int)PATTERN_NONE;
            currentPattern = static_cast<PatternType>(next);
            useChecker = (currentPattern == PATTERN_CHECKER); // backward compat flag
            break; }
        case GLFW_KEY_LEFT: // rotate left around Y
            rotationY += 0.05f;
            break;
        case GLFW_KEY_RIGHT: // rotate right around Y
            rotationY -= 0.05f;
            break;
        case GLFW_KEY_UP: // rotate up around X
            rotationX -= 0.05f;
            break;
        case GLFW_KEY_DOWN: // rotate down around X
            rotationX += 0.05f;
            break;
        }
    }
}

// mouse_button_callback — обработка нажатий кнопок мыши
// ПКМ: при нажатии включает режим вращения камеры «вслед за мышью».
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

// cursor_position_callback — обработка перемещения курсора
// При зажатой ПКМ поворачивает объект: горизонтальное движение — вокруг Y, вертикальное — вокруг X.
void cursor_position_callback(GLFWwindow*, double, double) {
    // Mouse-based rotation disabled; use arrow keys instead
}

// scroll_callback — обработка прокрутки колёсика мыши
// Двигает объект вдоль оси Z к/от камеры.
void scroll_callback(GLFWwindow*, double, double yoffset) {
    // Move object along Z axis to/from camera
    const float step = 0.5f;
    if (yoffset > 0) translateZ += step;
    else translateZ -= step;
}

// framebuffer_size_callback — обработка изменения размеров окна
// Обновляет размеры буфера кадра для последующего рендера.
void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    windowWidth = width;
    windowHeight = height;
}

// setupOpenGL — первичная настройка OpenGL-текстуры для вывода буфера кадра
// Создаёт 2D-текстуру, настраивает фильтрацию и выделяет временный буфер RGB.
void setupOpenGL() {
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    pixelData = new unsigned char[windowWidth * windowHeight * 3];
}

// render — один кадр рендера
// 1) Очищает экран, 2) рисует сцену в `Frame`, 3) загружает данные как текстуру и выводит полноэкранным прямоугольником.
void render() {
    glClear(GL_COLOR_BUFFER_BIT);
    Frame frame(windowWidth, windowHeight);
    Painter painter;
    painter.Draw(frame, legWidth, zoomScale, rotationX, rotationY, translateZ);

    unsigned char* frameData = frame.GetPixelData();
    for (int i = 0; i < windowWidth * windowHeight * 3; i++) pixelData[i] = frameData[i];

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, pixelData);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, -1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex2f( 1.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex2f( 1.0f,  1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f,  1.0f);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    std::stringstream info;
    const char* patternName = "none";
    switch (currentPattern) {
        case PATTERN_CHECKER: patternName = "checker"; break;
        case PATTERN_DOTS: patternName = "dots"; break;
        case PATTERN_STRIPES: patternName = "stripes"; break;
        case PATTERN_NONE: default: patternName = "none"; break;
    }
    info << "Lab 5 (macOS) - F8 proj, F4 pattern=" << patternName
         << ", +/- zoom, N/M alpha=" << (int)globalAlpha
         << ", ZBuf=" << (useZBuffer ? "on" : "off");
    std::cout << info.str() << std::endl;
}

// main — точка входа приложения
// Инициализирует GLFW, создаёт окно и цикл рендеринга.
int main() {
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) { std::cerr << "Failed to initialize GLFW" << std::endl; return -1; }
    window = glfwCreateWindow(windowWidth, windowHeight, "Lab 5 (macOS) - Hidden Surfaces", NULL, NULL);
    if (!window) { std::cerr << "Failed to create GLFW window" << std::endl; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSwapInterval(1);
    glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
    setupOpenGL();
    while (!glfwWindowShouldClose(window)) {
        render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    if (pixelData) delete[] pixelData;
    glDeleteTextures(1, &textureID);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}


