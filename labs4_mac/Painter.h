#ifndef PAINTER_H
#define PAINTER_H

#include <vector>
#include <cmath>
#include "Frame.h"
#include "Vector.h"
#include "Matrix.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Универсальная функция ограничения значения в диапазоне [min, max]
template <typename T>
constexpr const T& clamp(const T& value, const T& min, const T& max) {
	return (value < min) ? min : (value > max) ? max : value;
}

// Глобальная переменная для накопления времени анимации
float animationTime = 0;

// Типы проекций, используемые при отображении сцены
enum ProjectionType {
	CENTRAL,        // Центральная (перспективная) проекция
	ORTHOGRAPHIC,   // Ортографическая проекция
	ISOMETRIC,      // Изометрическая параллельная проекция
	DIMETRIC,       // Диметрическая параллельная проекция
	TRIMETRIC       // Триметрическая параллельная проекция
};
extern ProjectionType currentProjection; // Текущий тип проекции

// Режимы отображения геометрии
enum DisplayMode {
	WIREFRAME,             // Только каркас (рёбра)
	FACES,                 // Только грани (заливка)
	WIREFRAME_AND_FACES    // И каркас, и грани
};
extern DisplayMode currentDisplayMode; // Текущий режим отображения

// Описание полигона: вершины и цвет заливки
struct Polygon {
	std::vector<Vector> vertices; // Список вершин (3 или 4 вершины)
	COLOR color;                  // Цвет грани
};

// Вспомогательный класс для программной растеризации текстурированного квадрата
// (на данный момент не используется для верхней грани столешницы)
class QuadShader
{
	// Экранные координаты вершин
	Vector v0, v1, v2, v3;
	// Мировые координаты вершин
	Vector wv0, wv1, wv2, wv3;

	// Предвычисленные параметры рёбер для быстрых проверок
	float edge0_dx, edge0_dy;
	float edge1_dx, edge1_dy;
	float edge2_dx, edge2_dy;
	float edge3_dx, edge3_dy;

	// Ограничивающий прямоугольник для растеризации
	int minX, maxX, minY, maxY;

public:
	// Конструктор: принимает вершины в экранных и мировых координатах
	QuadShader(const std::vector<Vector>& screenVerts, const std::vector<Vector>& worldVerts)
	{
		v0 = screenVerts[0];
		v1 = screenVerts[1];
		v2 = screenVerts[2];
		v3 = screenVerts[3];

		wv0 = worldVerts[0];
		wv1 = worldVerts[1];
		wv2 = worldVerts[2];
		wv3 = worldVerts[3];

		// Предвычисляем параметры рёбер
		edge0_dx = v1.x - v0.x;
		edge0_dy = v1.y - v0.y;
		edge1_dx = v2.x - v1.x;
		edge1_dy = v2.y - v1.y;
		edge2_dx = v3.x - v2.x;
		edge2_dy = v3.y - v2.y;
		edge3_dx = v0.x - v3.x;
		edge3_dy = v0.y - v3.y;

		// Считаем ограничивающий прямоугольник
		minX = (int)std::floor(std::fmin(std::fmin(v0.x, v1.x), std::fmin(v2.x, v3.x)));
		maxX = (int)std::ceil(std::fmax(std::fmax(v0.x, v1.x), std::fmax(v2.x, v3.x)));
		minY = (int)std::floor(std::fmin(std::fmin(v0.y, v1.y), std::fmin(v2.y, v3.y)));
		maxY = (int)std::ceil(std::fmax(std::fmax(v0.y, v1.y), std::fmax(v2.y, v3.y)));

	}

	// Простейший процедурный «текстурный» узор (шахматная клетка)
	COLOR main(float wx, float wy)
	{
		float a = fmod(wx + 1, 0.4f);
		float b = fmod(wy + 1, 0.4f);
		if ((a > 0.2f) == (b > 0.2f))
			return COLOR(200, 200, 200);
		else
			return COLOR(20, 20, 0);
	}

	// Проверка принадлежности точки (x,y) внутренности квадрата
	bool isInside(int x, int y)
	{
		float fx = (float)x + 0.5f;
		float fy = (float)y + 0.5f;

		float edge0 = (fx - v0.x) * edge0_dy - (fy - v0.y) * edge0_dx;
		float edge1 = (fx - v1.x) * edge1_dy - (fy - v1.y) * edge1_dx;
		float edge2 = (fx - v2.x) * edge2_dy - (fy - v2.y) * edge2_dx;
		float edge3 = (fx - v3.x) * edge3_dy - (fy - v3.y) * edge3_dx;

		return (edge0 <= 0 && edge1 <= 0 && edge2 <= 0 && edge3 <= 0);
	}

	// Билинейная интерполяция мировых координат для точки (x,y) в экране
	void interpolateWorldCoordinates(int x, int y, float& wx, float& wy)
	{
		float denom = (v1.x - v0.x) * (v3.y - v0.y) - (v3.x - v0.x) * (v1.y - v0.y);

		float fx = (float)x + 0.5f;
		float fy = (float)y + 0.5f;

		float a = ((fx - v0.x) * (v3.y - v0.y) - (v3.x - v0.x) * (fy - v0.y)) / denom;
		float b = ((v1.x - v0.x) * (fy - v0.y) - (fx - v0.x) * (v1.y - v0.y)) / denom;

		a = clamp(a, 0.0f, 1.0f);
		b = clamp(b, 0.0f, 1.0f);

		wx = (1 - a) * (1 - b) * wv0.x + a * (1 - b) * wv1.x + a * b * wv2.x + (1 - a) * b * wv3.x;
		wy = (1 - a) * (1 - b) * wv0.y + a * (1 - b) * wv1.y + a * b * wv2.y + (1 - a) * b * wv3.y;
	}

	// Вычисление цвета пикселя в экранных координатах
	COLOR color(int x, int y)
	{
		if (isInside(x, y))
		{
			float wx, wy;
			interpolateWorldCoordinates(x, y, wx, wy);
			return main(wx, wy);
		}
		else
		{
			return COLOR(0, 0, 0, 0); // Прозрачный цвет
		}
	}

	// Возврат ограничивающего прямоугольника растеризации
	void getBounds(int& outMinX, int& outMaxX, int& outMinY, int& outMaxY)
	{
		outMinX = minX;
		outMaxX = maxX;
		outMinY = minY;
		outMaxY = maxY;
	}
};

// Основной класс «Художник», генерирующий и рисующий геометрию сцены
class Painter
{
private:
	// Добавляет к полигональной модели одну ножку стола
	void GenerateLeg(std::vector<struct Polygon>& polygons, float x, float y, float z, float legWidth, COLOR color) {
		polygons.push_back({ {Vector(x, y, z), Vector(x + legWidth, y, z), Vector(x + legWidth, y + legWidth, z), Vector(x, y + legWidth, z)}, color });
		polygons.push_back({ {Vector(x, y, z - 3), Vector(x + legWidth, y, z - 3), Vector(x + legWidth, y + legWidth, z - 3), Vector(x, y + legWidth, z - 3)}, color });
		polygons.push_back({ {Vector(x, y, z), Vector(x, y + legWidth, z), Vector(x, y + legWidth, z - 3), Vector(x, y, z - 3)}, color });
		polygons.push_back({ {Vector(x + legWidth, y, z), Vector(x + legWidth, y + legWidth, z), Vector(x + legWidth, y + legWidth, z - 3), Vector(x + legWidth, y, z - 3)}, color });
		polygons.push_back({ {Vector(x, y, z), Vector(x + legWidth, y, z), Vector(x + legWidth, y, z - 3), Vector(x, y, z - 3)}, color });
		polygons.push_back({ {Vector(x, y + legWidth, z), Vector(x + legWidth, y + legWidth, z), Vector(x + legWidth, y + legWidth, z - 3), Vector(x, y + legWidth, z - 3)}, color });
	}

	// Добавляет к полигональной модели грань столешницы и её верх/низ
	void GenerateTabletop(std::vector<struct Polygon>& polygons, float x, float y, float height, COLOR color) {
		polygons.push_back({ {Vector(x, y, 0), Vector(x + 2, y, 0), Vector(x + 2, y + 2, 0), Vector(x, y + 2, 0)}, color });
		polygons.push_back({ {Vector(x, y, height), Vector(x + 2, y, height), Vector(x + 2, y + 2, height), Vector(x, y + 2, height)}, color });
		polygons.push_back({ {Vector(x, y, 0), Vector(x, y + 2, 0), Vector(x, y + 2, height), Vector(x, y, height)}, color });
		polygons.push_back({ {Vector(x + 2, y, 0), Vector(x + 2, y + 2, 0), Vector(x + 2, y + 2, height), Vector(x + 2, y, height)}, color });
		polygons.push_back({ {Vector(x, y + 2, 0), Vector(x + 2, y + 2, 0), Vector(x + 2, y + 2, height), Vector(x, y + 2, height)}, color });
		polygons.push_back({ {Vector(x, y, 0), Vector(x + 2, y, 0), Vector(x + 2, y, height), Vector(x, y, height)}, color });
	}

	// Добавляет к полигональной модели поперечину
	void GenerateCrossbar(std::vector<struct Polygon>& polygons, float x, float y, float z, float legWidth, COLOR color) {
		polygons.push_back({ {Vector(x, y, z), Vector(x + legWidth, y, z), Vector(x + legWidth, y + 2, z), Vector(x, y + 2, z)}, color });
		polygons.push_back({ {Vector(x, y, z + legWidth), Vector(x + legWidth, y, z + legWidth), Vector(x + legWidth, y + 2, z + legWidth), Vector(x, y + 2, z + legWidth)}, color });
		polygons.push_back({ {Vector(x, y, z), Vector(x, y + 2, z), Vector(x, y + 2, z + legWidth), Vector(x, y, z + legWidth)}, color });
		polygons.push_back({ {Vector(x + legWidth, y, z), Vector(x + legWidth, y + 2, z), Vector(x + legWidth, y + 2, z + legWidth), Vector(x + legWidth, y, z + legWidth)}, color });
	}

public:
	// Главная функция отрисовки: формирует матрицы проекций и преобразований,
	// генерирует полигональную модель и растеризует её на буфер кадра
	void Draw(Frame& frame, float legWidth, float zoomScale, float rotationX, float rotationY)
	{
		Matrix projection_matrix_base = Matrix::Frustum(-0.5f * frame.width / frame.height, 0.5f * frame.width / frame.height, -0.5f, 0.5f, 1.0f, 20.0f);
		Matrix projection_matrix;

		switch (currentProjection) {
		case CENTRAL:
			projection_matrix = Matrix::Frustum(-0.5f * frame.width / frame.height, 0.5f * frame.width / frame.height, -0.5f, 0.5f, 1.0f, 20.0f);
			break;
		case ORTHOGRAPHIC:
			projection_matrix = Matrix::Ortho(-4.0f * frame.width / frame.height, 4.0f * frame.width / frame.height, -4.0f, 4.0f, 4.0f, 400.0f);
			break;
		case ISOMETRIC:
			projection_matrix = Matrix::IsometricProjection(-3.0f * frame.width / frame.height * zoomScale, 3.0f * frame.width / frame.height * zoomScale, -3.0f * zoomScale, 3.0f * zoomScale, 1.0f, 20.0f);
			break;
		case DIMETRIC:
			projection_matrix = Matrix::DimetricProjection(-3.0f * frame.width / frame.height * zoomScale, 3.0f * frame.width / frame.height * zoomScale, -3.0f * zoomScale, 3.0f * zoomScale, 1.0f, 20.0f);
			break;
		case TRIMETRIC:
			projection_matrix = Matrix::TrimetricProjection(-3.0f * frame.width / frame.height * zoomScale, 3.0f * frame.width / frame.height * zoomScale, -3.0f * zoomScale, 3.0f * zoomScale, 1.0f, 20.0f);
			break;
		}

		// Набор общих матриц вида/проекции/вьюпорта для четырёх видов
		Matrix general_matrices[4] = {
			Matrix::RotationX(-M_PI / 2) * Matrix::RotationY(M_PI / 2) * Matrix::Translation(0, 0, -8) * projection_matrix_base * Matrix::Viewport(0, frame.height / 2, frame.width / 2, frame.height / 2),
			Matrix::RotationX(-M_PI / 2) * Matrix::RotationY(M_PI) * Matrix::Translation(0, 0, -8) * projection_matrix_base * Matrix::Viewport(frame.width / 2, frame.height / 2, frame.width / 2, frame.height / 2),
			Matrix::RotationZ(M_PI / 2) * Matrix::Translation(0, 0, -8) * projection_matrix_base * Matrix::Viewport(0, 0, frame.width / 2, frame.height / 2),
			Matrix::Scale(zoomScale, zoomScale, zoomScale) * Matrix::RotationX(rotationX) * Matrix::RotationY(rotationY) * Matrix::Translation(0, 0, -8) * projection_matrix * Matrix::Viewport(frame.width / 2, 0, frame.width / 2, frame.height / 2)
		};

		for (int part = 0; part < 4; part++) {
			Matrix current_matrix = general_matrices[part];
			std::vector<struct Polygon> polygons;

			// Генерация геометрии первого стола
			GenerateLeg(polygons, -1, -1, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, 1 - legWidth, -1, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, -1, 1 - legWidth, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, 1 - legWidth, 1 - legWidth, 0, legWidth, COLOR(230, 35, 35));
			GenerateTabletop(polygons, -1, -1, 0.2f, COLOR(255, 255, 255));
			GenerateCrossbar(polygons, -1, -1, -2.5f, legWidth, COLOR(0, 0, 255));

			// Генерация геометрии второго стола 
			GenerateLeg(polygons, 2, -1, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, 4 - legWidth, -1, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, 2, 1 - legWidth, 0, legWidth, COLOR(230, 35, 35));
			GenerateLeg(polygons, 4 - legWidth, 1 - legWidth, 0, legWidth, COLOR(230, 35, 35));
			GenerateTabletop(polygons, 2, -1, 0.2f, COLOR(255, 255, 255));
			GenerateCrossbar(polygons, 2, -1, -2.5f, legWidth, COLOR(0, 0, 255));

			// Преобразование и растеризация
			for (struct Polygon& poly : polygons) {
				std::vector<Vector> transformed_vertices;
				for (Vector v : poly.vertices) {
					Vector tv = v * current_matrix;
					tv.x /= tv.w;
					tv.y /= tv.w;
					tv.z /= tv.w;
					transformed_vertices.push_back(tv);
				}

				// Определяем верхнюю грань столешницы (z == 0.2f у всех вершин)
				bool isTabletopTopFace = false;
				if (poly.vertices.size() == 4 &&
					poly.vertices[0].z == 0.2f &&
					poly.vertices[1].z == 0.2f &&
					poly.vertices[2].z == 0.2f &&
					poly.vertices[3].z == 0.2f) {
					isTabletopTopFace = true;
				}

				if (isTabletopTopFace) {
					// Рисуем верх столешницы сплошным цветом (без шахматного узора)
					frame.Quad(
						transformed_vertices[0].x, transformed_vertices[0].y, transformed_vertices[0].z,
						transformed_vertices[1].x, transformed_vertices[1].y, transformed_vertices[1].z,
						transformed_vertices[2].x, transformed_vertices[2].y, transformed_vertices[2].z,
						transformed_vertices[3].x, transformed_vertices[3].y, transformed_vertices[3].z,
						poly.color);
				}
				else {
					// Рисуем грани (треугольники/квадраты)
					if (currentDisplayMode == FACES || currentDisplayMode == WIREFRAME_AND_FACES) {
						if (poly.vertices.size() == 4) {
							frame.Quad(transformed_vertices[0].x, transformed_vertices[0].y, transformed_vertices[0].z,
								transformed_vertices[1].x, transformed_vertices[1].y, transformed_vertices[1].z,
								transformed_vertices[2].x, transformed_vertices[2].y, transformed_vertices[2].z,
								transformed_vertices[3].x, transformed_vertices[3].y, transformed_vertices[3].z,
								poly.color);
						}
						else if (poly.vertices.size() == 3) {
							frame.Triangle(transformed_vertices[0].x, transformed_vertices[0].y, transformed_vertices[0].z,
								transformed_vertices[1].x, transformed_vertices[1].y, transformed_vertices[1].z,
								transformed_vertices[2].x, transformed_vertices[2].y, transformed_vertices[2].z,
								poly.color);
						}
					}

					// Рисуем рёбра полигона (каркас)
					if (currentDisplayMode == WIREFRAME || currentDisplayMode == WIREFRAME_AND_FACES) {
						for (size_t i = 0; i < transformed_vertices.size(); i++) {
							Vector v0 = transformed_vertices[i];
							Vector v1 = transformed_vertices[(i + 1) % transformed_vertices.size()];
							frame.DrawLine((int)(v0.x + 0.5f), (int)(v0.y + 0.5f), (int)(v1.x + 0.5f), (int)(v1.y + 0.5f), COLOR(0, 0, 0));
						}
					}
				}
			}
		}
	}
};

#endif // PAINTER_H
