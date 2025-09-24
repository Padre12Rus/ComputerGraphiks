#include "Frame.h"
#include "Painter.h"
#include <iostream>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#endif

// Глобальные переменные
Painter painter;
Frame* currentFrame = nullptr;
int windowWidth = 800;
int windowHeight = 600;
bool isRunning = true;
bool isPaused = false;

// Глобальная переменная для угла анимации
float global_angle = 0.0f;

// Функции
void display();
void reshape(int width, int height);
void timer(int value);
void keyboard(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);
void idle();

int main(int argc, char** argv)
{
    // Инициализация GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Луна, Солнце, Земля - macOS версия");

    // Настройка OpenGL
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Установка функций обратного вызова
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(1000 / 60, timer, 0); // 60 FPS
    glutIdleFunc(idle);

    // Инициализация рандома
    srand((unsigned int)time(nullptr));

    // Вывод инструкций
    std::cout << "=== Луна, Солнце, Земля - macOS версия ===" << std::endl;
    std::cout << "Управление:" << std::endl;
    std::cout << "  ESC - выход" << std::endl;
    std::cout << "  R - сброс анимации" << std::endl;
    std::cout << "  P - пауза/возобновление" << std::endl;
    std::cout << "  F2 - уменьшение разрешения" << std::endl;
    std::cout << "  F3 - увеличение разрешения" << std::endl;
    std::cout << "  SPACE - показать/скрыть информацию" << std::endl;
    std::cout << std::endl;

    // Запуск главного цикла
    glutMainLoop();
    return 0;
}

void display()
{
    if (!isRunning) return;

    // Создаем фрейм для рендеринга
    if (currentFrame) {
        delete currentFrame;
    }
    currentFrame = new Frame(windowWidth, windowHeight);

    // Рисуем сцену
    painter.Draw(*currentFrame);

    // Рендерим фрейм
    currentFrame->RenderScaled(windowWidth, windowHeight);

    // Обмениваем буферы
    glutSwapBuffers();
}

void reshape(int width, int height)
{
    windowWidth = width;
    windowHeight = height;
    
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, width, height, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void timer(int /*value*/)
{
    if (!isPaused) {
        global_angle += 0.03f;
        if (global_angle >= 2.0f * M_PI) {
            global_angle -= 2.0f * M_PI;
        }
    }
    
    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0); // 60 FPS
}

void keyboard(unsigned char key, int /*x*/, int /*y*/)
{
    switch (key) {
        case 27: // ESC
            std::cout << "Выход из программы..." << std::endl;
            exit(0);
            break;
            
        case 'r':
        case 'R':
            // Сброс анимации
            global_angle = 0.0f;
            painter.moon_angle = 0.0f;
            painter.orbit_var = 0.0f;
            painter.comets.clear();
            std::cout << "Анимация сброшена" << std::endl;
            break;
            
        case 'p':
        case 'P':
            // Пауза/возобновление
            isPaused = !isPaused;
            std::cout << (isPaused ? "Пауза" : "Возобновление") << std::endl;
            break;
            
        case ' ':
            // Показать информацию
            std::cout << "=== Информация о сцене ===" << std::endl;
            std::cout << "Размер окна: " << windowWidth << "x" << windowHeight << std::endl;
            std::cout << "Угол анимации: " << global_angle << " рад" << std::endl;
            std::cout << "Угол Луны: " << painter.moon_angle << " рад" << std::endl;
            std::cout << "Вариация орбиты: " << painter.orbit_var << std::endl;
            std::cout << "Количество комет: " << painter.comets.size() << std::endl;
            std::cout << "Солнце: (" << painter.sun_x << ", " << painter.sun_y << ") R=" << painter.sun_r << std::endl;
            std::cout << "Земля: (" << painter.planet_x << ", " << painter.planet_y << ") R=" << painter.planet_r << std::endl;
            std::cout << "Луна: R=" << painter.moon_r << " Орбита=" << painter.moon_orbit_base << "±" << painter.moon_orbit_amp << std::endl;
            break;
            
        case 'h':
        case 'H':
            // Показать справку
            std::cout << "=== Справка ===" << std::endl;
            std::cout << "ESC - выход" << std::endl;
            std::cout << "R - сброс анимации" << std::endl;
            std::cout << "P - пауза/возобновление" << std::endl;
            std::cout << "F2 - уменьшение разрешения" << std::endl;
            std::cout << "F3 - увеличение разрешения" << std::endl;
            std::cout << "SPACE - показать информацию" << std::endl;
            std::cout << "H - показать эту справку" << std::endl;
            break;
    }
}

void specialKeys(int key, int /*x*/, int /*y*/)
{
    switch (key) {
        case GLUT_KEY_F2:
            // Уменьшение разрешения
            windowWidth = windowWidth / 2;
            windowHeight = windowHeight / 2;
            if (windowWidth < 200) windowWidth = 200;
            if (windowHeight < 150) windowHeight = 150;
            glutReshapeWindow(windowWidth, windowHeight);
            std::cout << "Разрешение уменьшено: " << windowWidth << "x" << windowHeight << std::endl;
            break;
            
        case GLUT_KEY_F3:
            // Увеличение разрешения
            windowWidth = windowWidth * 2;
            windowHeight = windowHeight * 2;
            if (windowWidth > 1600) windowWidth = 1600;
            if (windowHeight > 1200) windowHeight = 1200;
            glutReshapeWindow(windowWidth, windowHeight);
            std::cout << "Разрешение увеличено: " << windowWidth << "x" << windowHeight << std::endl;
            break;
            
        case GLUT_KEY_UP:
            // Увеличить скорость анимации
            painter.moon_angle += 0.1f;
            std::cout << "Скорость анимации увеличена" << std::endl;
            break;
            
        case GLUT_KEY_DOWN:
            // Уменьшить скорость анимации
            painter.moon_angle -= 0.1f;
            std::cout << "Скорость анимации уменьшена" << std::endl;
            break;
            
        case GLUT_KEY_LEFT:
            // Увеличить размер Луны
            painter.moon_r += 2.0f;
            if (painter.moon_r > 50.0f) painter.moon_r = 50.0f;
            std::cout << "Размер Луны увеличен: " << painter.moon_r << std::endl;
            break;
            
        case GLUT_KEY_RIGHT:
            // Уменьшить размер Луны
            painter.moon_r -= 2.0f;
            if (painter.moon_r < 5.0f) painter.moon_r = 5.0f;
            std::cout << "Размер Луны уменьшен: " << painter.moon_r << std::endl;
            break;
    }
}

void idle()
{
    // Дополнительная обработка в свободное время
    // Можно добавить логику для плавного изменения параметров
}
