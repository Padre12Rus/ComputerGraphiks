#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <cmath>

// Вектор в 2D
struct Vec2
{
    float x;
    float y;

    Vec2(float _x = 0, float _y = 0) : x(_x), y(_y) {}
    
    // Операторы для векторов
    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }
    
    Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }
    
    Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }
    
    float dot(const Vec2& other) const {
        return x * other.x + y * other.y;
    }
    
    float length() const {
        return sqrt(x * x + y * y);
    }
    
    Vec2 normalize() const {
        float len = length();
        if (len < 1e-6f) return Vec2(0, 0);
        return Vec2(x / len, y / len);
    }
};

// Матрица 3x3 для аффинных преобразований
// Элементы в формате m[row][col], индексы от 0
class Mat3x3
{
public:
    float m[3][3];

    // Конструктор единичной матрицы
    Mat3x3()
    {
        Identity();
    }

    // Конструктор с заданными элементами
    Mat3x3(float m00, float m01, float m02,
        float m10, float m11, float m12,
        float m20, float m21, float m22)
    {
        m[0][0] = m00; m[0][1] = m01; m[0][2] = m02;
        m[1][0] = m10; m[1][1] = m11; m[1][2] = m12;
        m[2][0] = m20; m[2][1] = m21; m[2][2] = m22;
    }

    // Создать единичную матрицу
    void Identity()
    {
        m[0][0] = 1.f; m[0][1] = 0.f; m[0][2] = 0.f;
        m[1][0] = 0.f; m[1][1] = 1.f; m[1][2] = 0.f;
        m[2][0] = 0.f; m[2][1] = 0.f; m[2][2] = 1.f;
    }

    // Умножение матриц 3x3
    Mat3x3 operator*(const Mat3x3& other) const
    {
        Mat3x3 result;
        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                result.m[r][c] = 0.f;
                for (int k = 0; k < 3; k++)
                {
                    result.m[r][c] += m[r][k] * other.m[k][c];
                }
            }
        }
        return result;
    }

    // Умножение на вектор (однородные координаты для (x, y, 1))
    Vec2 operator*(const Vec2& v) const
    {
        float nx = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * 1.f;
        float ny = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * 1.f;
        return Vec2(nx, ny);
    }

    // Статические методы создания матриц преобразований:
    
    // 1. Матрица переноса
    static Mat3x3 Translation(float tx, float ty)
    {
        return Mat3x3(1, 0, tx,
            0, 1, ty,
            0, 0, 1);
    }

    // 2. Матрица масштабирования
    static Mat3x3 Scale(float sx, float sy)
    {
        return Mat3x3(sx, 0, 0,
            0, sy, 0,
            0, 0, 1);
    }

    // 3. Матрица поворота (угол в радианах)
    static Mat3x3 Rotation(float angle)
    {
        float c = cosf(angle);
        float s = sinf(angle);
        return Mat3x3(c, -s, 0,
            s, c, 0,
            0, 0, 1);
    }

    // 4. Матрица отражения относительно X (горизонталь)
    static Mat3x3 ReflectX()
    {
        return Mat3x3(1, 0, 0,
            0, -1, 0,
            0, 0, 1);
    }

    // 5. Матрица отражения относительно Y (вертикаль)
    static Mat3x3 ReflectY()
    {
        return Mat3x3(-1, 0, 0,
            0, 1, 0,
            0, 0, 1);
    }

    // 6. Матрица сдвига по X
    static Mat3x3 ShearX(float shx)
    {
        return Mat3x3(1, shx, 0,
            0, 1, 0,
            0, 0, 1);
    }

    // 7. Матрица сдвига по Y
    static Mat3x3 ShearY(float shy)
    {
        return Mat3x3(1, 0, 0,
            shy, 1, 0,
            0, 0, 1);
    }

    // 8. Транспонирование матрицы
    Mat3x3 Transpose() const
    {
        return Mat3x3(m[0][0], m[1][0], m[2][0],
            m[0][1], m[1][1], m[2][1],
            m[0][2], m[1][2], m[2][2]);
    }

    // 9. Обратная матрица (для невырожденных матриц)
    Mat3x3 Inverse() const
    {
        float det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
                   m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                   m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        
        if (fabs(det) < 1e-6f) {
            return Mat3x3(); // Возвращаем единичную матрицу если детерминант близок к нулю
        }
        
        float invDet = 1.0f / det;
        
        return Mat3x3(
            (m[1][1] * m[2][2] - m[1][2] * m[2][1]) * invDet,
            (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * invDet,
            (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * invDet,
            
            (m[1][2] * m[2][0] - m[1][0] * m[2][2]) * invDet,
            (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * invDet,
            (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * invDet,
            
            (m[1][0] * m[2][1] - m[1][1] * m[2][0]) * invDet,
            (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * invDet,
            (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * invDet
        );
    }

    // 10. Комбинированное преобразование: поворот вокруг точки
    static Mat3x3 RotationAroundPoint(float angle, float px, float py)
    {
        return Translation(px, py) * Rotation(angle) * Translation(-px, -py);
    }

    // 11. Комбинированное преобразование: масштабирование относительно точки
    static Mat3x3 ScaleAroundPoint(float sx, float sy, float px, float py)
    {
        return Translation(px, py) * Scale(sx, sy) * Translation(-px, -py);
    }

    // 12. Отладочный вывод матрицы
    void Print() const
    {
        printf("Mat3x3:\n");
        printf("[%6.3f %6.3f %6.3f]\n", m[0][0], m[0][1], m[0][2]);
        printf("[%6.3f %6.3f %6.3f]\n", m[1][0], m[1][1], m[1][2]);
        printf("[%6.3f %6.3f %6.3f]\n", m[2][0], m[2][1], m[2][2]);
    }
};

#endif // TRANSFORM_H
