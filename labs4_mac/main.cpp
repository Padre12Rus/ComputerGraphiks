// main.cpp - macOS версия с GLFW и OpenGL (текстурный вывод буфера кадра)

#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>
#include <sstream>
#include "Frame.h"
#include "Painter.h"

// Глобальные параметры окна и состояния взаимодействия
GLFWwindow* window;                 // Окно GLFW
float legWidth = 0.1f;              // Толщина ножек стола
bool showEdges = true;              // Флаг показа рёбер (для будущего использования)
bool showFaces = true;              // Флаг показа граней (для будущего использования)
float zoomScale = 1.0f;             // Масштаб сцены
float rotationX = 0.0f;             // Поворот вокруг оси X
float rotationY = 0.0f;             // Поворот вокруг оси Y
bool isRightMouseButtonDown = false;// Состояние правой кнопки мыши
double lastMouseX = 0.0;            // Последняя позиция курсора X
double lastMouseY = 0.0;            // Последняя позиция курсора Y
DisplayMode currentDisplayMode = WIREFRAME_AND_FACES; // Текущий режим отображения
ProjectionType currentProjection = CENTRAL;           // Текущий тип проекции

// Размеры окна
int windowWidth = 800;
int windowHeight = 600;

// Текстура OpenGL для вывода буфера кадра
GLuint textureID;
unsigned char* pixelData = nullptr; // Временный буфер для передачи в текстуру

// Обработчик ошибок GLFW
void error_callback(int, const char* description) {
	std::cerr << "Error: " << description << std::endl;
}

// Обработчик клавиатуры
void key_callback(GLFWwindow* window, int key, int, int action, int) {
	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, GLFW_TRUE);
				break;
			case GLFW_KEY_F8:
				currentProjection = static_cast<ProjectionType>((currentProjection + 1) % 5);
				break;
			case GLFW_KEY_EQUAL: // '+'
				zoomScale += 0.1f;
				break;
			case GLFW_KEY_MINUS: // '-'
				zoomScale = std::max(0.1f, zoomScale - 0.1f);
				break;
			case GLFW_KEY_F4:
				currentDisplayMode = static_cast<DisplayMode>((currentDisplayMode + 1) % 3);
				break;
			case GLFW_KEY_F1:
				std::cout << "Работу выполнил студент группы ПВ-222 Черкашин К.Г." << std::endl;
				break;
		}
	}
}

// Обработчик нажатий мыши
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

// Обработчик перемещения курсора
void cursor_position_callback(GLFWwindow*, double xpos, double ypos) {
	if (isRightMouseButtonDown) {
		const float rotationSpeed = 0.005f;
		double deltaX = xpos - lastMouseX;
		double deltaY = ypos - lastMouseY;
		rotationX += (float)(deltaY * rotationSpeed);
		rotationY += (float)(deltaX * rotationSpeed);
		lastMouseX = xpos;
		lastMouseY = ypos;
	}
}

// Обработчик колеса мыши (меняет толщину ножек)
void scroll_callback(GLFWwindow*, double, double yoffset) {
	if (yoffset > 0) {
		legWidth += 0.05f;
	} else if (legWidth > 0.05f) {
		legWidth -= 0.05f;
	}
}

// Обработчик изменения размера окна (здесь только сохраняем размеры)
void framebuffer_size_callback(GLFWwindow*, int width, int height) {
	windowWidth = width;
	windowHeight = height;
}

// Первичная настройка OpenGL: создаём текстуру и задаём параметры
void setupOpenGL() {
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	pixelData = new unsigned char[windowWidth * windowHeight * 3];
}

// Кадровый рендеринг: рисуем в программный буфер, затем выводим как текстуру на весь экран
void render() {
	// 1) Формируем кадр в программном буфере
	Frame frame(windowWidth, windowHeight);
	auto start = std::chrono::high_resolution_clock::now();
	Painter painter;
	painter.Draw(frame, legWidth, zoomScale, rotationX, rotationY);
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	// 2) Переносим RGB-данные в текстуру
	unsigned char* frameData = frame.GetPixelData();
	for (int i = 0; i < windowWidth * windowHeight * 3; i++) {
		pixelData[i] = frameData[i];
	}
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, pixelData);

	// 3) Рисуем полноэкранный прямоугольник с этой текстурой
	glClear(GL_COLOR_BUFFER_BIT);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, -1.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex2f( 1.0f, -1.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex2f( 1.0f,  1.0f);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f,  1.0f);
	glEnd();
	glDisable(GL_TEXTURE_2D);

	// 4) В консоль выводим диагностическую информацию
	std::stringstream info;
	info << "Время перерисовки: " << duration.count() << " мс\n";
	switch (currentProjection) {
		case CENTRAL:      info << "Центральная проекция\nF8 — изменить проекцию\n"; break;
		case ORTHOGRAPHIC: info << "Ортографическая проекция\nF8 — изменить проекцию\n"; break;
		case ISOMETRIC:    info << "Изометрическая проекция\nF8 — изменить проекцию\n"; break;
		case DIMETRIC:     info << "Диметрическая проекция\nF8 — изменить проекцию\n"; break;
		case TRIMETRIC:    info << "Триметрическая проекция\nF8 — изменить проекцию\n"; break;
	}
	switch (currentDisplayMode) {
		case WIREFRAME:             info << "Только каркас (F4 — смена)"; break;
		case FACES:                 info << "Только грани (F4 — смена)"; break;
		case WIREFRAME_AND_FACES:   info << "Каркас и грани (F4 — смена)"; break;
	}
	std::cout << info.str() << std::endl;
}

int main() {
	// Инициализация GLFW
	glfwSetErrorCallback(error_callback);
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return -1;
	}

	// Создание окна
	window = glfwCreateWindow(windowWidth, windowHeight,
		"Лабораторная работа №4. Аффинные преобразования в пространстве (macOS)",
		NULL, NULL);
	if (!window) {
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	// Подписка на события
	glfwSetKeyCallback(window, key_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetScrollCallback(window, scroll_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSwapInterval(1); // Включаем VSync

	// Настройка фона и инициализация текстурного вывода
	glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
	setupOpenGL();

	// Главный цикл
	while (!glfwWindowShouldClose(window)) {
		render();
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// Освобождение ресурсов
	if (pixelData) {
		delete[] pixelData;
	}
	glDeleteTextures(1, &textureID);
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}