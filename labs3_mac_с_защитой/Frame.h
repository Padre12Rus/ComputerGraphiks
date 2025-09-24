#ifndef FRAME_H
#define FRAME_H

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#endif

#include <vector>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Глобальная переменная для угла анимации
extern float global_angle;

// Структура цвета
struct COLOR {
    unsigned char RED, GREEN, BLUE, ALPHA;
    
    COLOR(unsigned char r = 0, unsigned char g = 0, unsigned char b = 0, unsigned char a = 255) 
        : RED(r), GREEN(g), BLUE(b), ALPHA(a) {}
};

// Класс Frame для macOS с OpenGL рендерингом
class Frame {
private:
    int width, height;
    std::vector<COLOR> pixels;
    
public:
    Frame(int w, int h) : width(w), height(h) {
        pixels.resize(w * h);
        // Инициализируем прозрачным цветом
        for (int i = 0; i < w * h; i++) {
            pixels[i] = COLOR(0, 0, 0, 0);
        }
    }
    
    // Установка пикселя
    void SetPixel(int x, int y, COLOR color) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            pixels[y * width + x] = color;
        }
    }
    
    // Получение пикселя
    COLOR GetPixel(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return pixels[y * width + x];
        }
        return COLOR(0, 0, 0, 0);
    }
    
    // Очистка фрейма
    void Clear(COLOR color = COLOR(0, 0, 0, 0)) {
        for (int i = 0; i < width * height; i++) {
            pixels[i] = color;
        }
    }
    
    // Рендеринг фрейма в OpenGL
    void Render() {
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Рисуем пиксели как точки
        glBegin(GL_POINTS);
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                COLOR color = GetPixel(x, y);
                if (color.ALPHA > 0) { // Рисуем только непрозрачные пиксели
                    glColor4ub(color.RED, color.GREEN, color.BLUE, color.ALPHA);
                    glVertex2i(x, y);
                }
            }
        }
        glEnd();
    }
    
    // Рендеринг с масштабированием
    void RenderScaled(int targetWidth, int targetHeight) {
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Устанавливаем ортогональную проекцию
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, targetWidth, targetHeight, 0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        
        // Рисуем пиксели с масштабированием
        float scaleX = (float)targetWidth / width;
        float scaleY = (float)targetHeight / height;
        
        glBegin(GL_POINTS);
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                COLOR color = GetPixel(x, y);
                if (color.ALPHA > 0) {
                    glColor4ub(color.RED, color.GREEN, color.BLUE, color.ALPHA);
                    glVertex2f(x * scaleX, y * scaleY);
                }
            }
        }
        glEnd();
    }
    
    // Алгоритм Брезенхейма для окружности
    void Circle(int cx, int cy, int radius, COLOR color) {
        int x = 0, y = radius, d = 3 - 2 * radius;
        
        auto plot = [&](int px, int py) {
            SetPixel(cx + px, cy + py, color);
            SetPixel(cx - px, cy + py, color);
            SetPixel(cx + px, cy - py, color);
            SetPixel(cx - px, cy - py, color);
            SetPixel(cx + py, cy + px, color);
            SetPixel(cx - py, cy + px, color);
            SetPixel(cx + py, cy - px, color);
            SetPixel(cx - py, cy - px, color);
        };
        
        while (y >= x) {
            plot(x, y);
            if (d > 0) {
                y--;
                d += 4 * (x - y) + 10;
            } else {
                d += 4 * x + 6;
            }
            x++;
        }
    }
    
    // Алгоритм Брезенхейма для линии
    void Line(int x0, int y0, int x1, int y1, COLOR color) {
        int dx = abs(x1 - x0);
        int dy = abs(y1 - y0);
        int sx = (x0 < x1) ? 1 : -1;
        int sy = (y0 < y1) ? 1 : -1;
        int err = dx - dy;
        
        int x = x0, y = y0;
        
        while (true) {
            SetPixel(x, y, color);
            
            if (x == x1 && y == y1) break;
            
            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                x += sx;
            }
            if (e2 < dx) {
                err += dx;
                y += sy;
            }
        }
    }
    
    // Заливка круга
    void FillCircle(int cx, int cy, int radius, COLOR color) {
        for (int y = cy - radius; y <= cy + radius; y++) {
            for (int x = cx - radius; x <= cx + radius; x++) {
                int dx = x - cx;
                int dy = y - cy;
                if (dx * dx + dy * dy <= radius * radius) {
                    SetPixel(x, y, color);
                }
            }
        }
    }
    
    // Заливка круга с градиентом
    void FillCircleGradient(int cx, int cy, int radius, COLOR centerColor, COLOR edgeColor) {
        for (int y = cy - radius; y <= cy + radius; y++) {
            for (int x = cx - radius; x <= cx + radius; x++) {
                int dx = x - cx;
                int dy = y - cy;
                float distance = sqrt(dx * dx + dy * dy);
                
                if (distance <= radius) {
                    float t = distance / radius;
                    COLOR color;
                    color.RED = (unsigned char)(centerColor.RED * (1 - t) + edgeColor.RED * t);
                    color.GREEN = (unsigned char)(centerColor.GREEN * (1 - t) + edgeColor.GREEN * t);
                    color.BLUE = (unsigned char)(centerColor.BLUE * (1 - t) + edgeColor.BLUE * t);
                    color.ALPHA = (unsigned char)(centerColor.ALPHA * (1 - t) + edgeColor.ALPHA * t);
                    SetPixel(x, y, color);
                }
            }
        }
    }
    
    // Геттеры для размеров
    int getWidth() const { return width; }
    int getHeight() const { return height; }
};

#endif // FRAME_H
