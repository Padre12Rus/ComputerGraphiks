#ifndef MATRIX_H
#define MATRIX_H

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Предварительное объявление класса Vector
class Vector;

// Класс 4x4 матрицы для аффинных и проекционных преобразований
class Matrix
{
	float M[4][4]; // Элементы матрицы построчно
public:

	// Единичная матрица по умолчанию
	Matrix() : M{
		{ 1, 0, 0, 0 },
		{ 0, 1, 0, 0 },
		{ 0, 0, 1, 0 },
		{ 0, 0, 0, 1 } }
	{}

	// Инициализация матрицы значениями по элементам
	Matrix(float A00, float A01, float A02, float A03,
		float A10, float A11, float A12, float A13,
		float A20, float A21, float A22, float A23,
		float A30, float A31, float A32, float A33) : M{
			{ A00, A01, A02, A03 },
			{ A10, A11, A12, A13 },
			{ A20, A21, A22, A23 },
			{ A30, A31, A32, A33 } }
	{}

	// Инициализация матрицы из массива 4x4
	Matrix(const float A[4][4]) : M{
		{ A[0][0], A[0][1], A[0][2], A[0][3] },
		{ A[1][0], A[1][1], A[1][2], A[1][3] },
		{ A[2][0], A[2][1], A[2][2], A[2][3] },
		{ A[3][0], A[3][1], A[3][2], A[3][3] } }
	{}

	// Перемножение матриц 4x4
	Matrix operator * (const Matrix& A) const
	{
		Matrix R;
		int i, j;
		for (i = 0; i < 4; i++)
			for (j = 0; j < 4; j++)
				R.M[i][j] = M[i][0] * A.M[0][j] + M[i][1] * A.M[1][j] + M[i][2] * A.M[2][j] + M[i][3] * A.M[3][j];
		return R;
	}

	// Вращение вокруг оси X на угол Angle (радианы)
	static Matrix RotationX(float Angle)
	{
		Matrix R;
		float cosA = cos(Angle);
		float sinA = sin(Angle);
		R.M[0][0] = 1; R.M[0][1] = 0;    R.M[0][2] = 0;    R.M[0][3] = 0;
		R.M[1][0] = 0; R.M[1][1] = cosA; R.M[1][2] = sinA; R.M[1][3] = 0;
		R.M[2][0] = 0; R.M[2][1] = -sinA; R.M[2][2] = cosA; R.M[2][3] = 0;
		R.M[3][0] = 0; R.M[3][1] = 0;    R.M[3][2] = 0;    R.M[3][3] = 1;
		return R;
	}

	// Вращение вокруг оси Y на угол Angle (радианы)
	static Matrix RotationY(float Angle)
	{
		Matrix R;
		float cosA = cos(Angle);
		float sinA = sin(Angle);
		R.M[0][0] = cosA; R.M[0][1] = 0; R.M[0][2] = -sinA; R.M[0][3] = 0;
		R.M[1][0] = 0;    R.M[1][1] = 1; R.M[1][2] = 0;    R.M[1][3] = 0;
		R.M[2][0] = sinA; R.M[2][1] = 0; R.M[2][2] = cosA; R.M[2][3] = 0;
		R.M[3][0] = 0;    R.M[3][1] = 0; R.M[3][2] = 0;    R.M[3][3] = 1;
		return R;
	}

	// Вращение вокруг оси Z на угол Angle (радианы)
	static Matrix RotationZ(float Angle)
	{
		Matrix R;
		float cosA = cos(Angle);
		float sinA = sin(Angle);
		R.M[0][0] = cosA; R.M[0][1] = sinA; R.M[0][2] = 0; R.M[0][3] = 0;
		R.M[1][0] = -sinA; R.M[1][1] = cosA; R.M[1][2] = 0; R.M[1][3] = 0;
		R.M[2][0] = 0;    R.M[2][1] = 0;    R.M[2][2] = 1; R.M[2][3] = 0;
		R.M[3][0] = 0;    R.M[3][1] = 0;    R.M[3][2] = 0; R.M[3][3] = 1;
		return R;
	}

	// Перенос на (dx, dy, dz)
	static Matrix Translation(float dx, float dy, float dz)
	{
		Matrix R;
		R.M[0][0] = 1;  R.M[0][1] = 0;  R.M[0][2] = 0;  R.M[0][3] = 0;
		R.M[1][0] = 0;  R.M[1][1] = 1;  R.M[1][2] = 0;  R.M[1][3] = 0;
		R.M[2][0] = 0;  R.M[2][1] = 0;  R.M[2][2] = 1;  R.M[2][3] = 0;
		R.M[3][0] = dx; R.M[3][1] = dy; R.M[3][2] = dz; R.M[3][3] = 1;
		return R;
	}

	// Масштабирование по осям (kx, ky, kz)
	static Matrix Scale(float kx, float ky, float kz)
	{
		Matrix R;
		R.M[0][0] = kx;  R.M[0][1] = 0;   R.M[0][2] = 0;   R.M[0][3] = 0;
		R.M[1][0] = 0;   R.M[1][1] = ky;  R.M[1][2] = 0;   R.M[1][3] = 0;
		R.M[2][0] = 0;   R.M[2][1] = 0;   R.M[2][2] = kz;  R.M[2][3] = 0;
		R.M[3][0] = 0;   R.M[3][1] = 0;   R.M[3][2] = 0;   R.M[3][3] = 1;
		return R;
	}

	// Преобразование в координаты viewport'а окна
	// X0,Y0 — левый верхний угол; width,height — размеры; near/far — диапазон z
	static Matrix Viewport(float X0, float Y0, float width, float height, float nearPlane = -1.0f, float farPlane = 1.0f)
	{
		return Matrix(
			width / 2, 0, 0, 0,
			0, height / 2, 0, 0,
			0, 0, (farPlane - nearPlane) / 2, 0,
			X0 + width / 2, Y0 + height / 2, (farPlane + nearPlane) / 2, 1);
	}

	// Перспективная проекция усечённой пирамидой (frustum)
	static Matrix Frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane)
	{
		float width = right - left;
		float invheight = top - bottom;
		float clip = farPlane - nearPlane;
		Matrix R;
		R.M[0][0] = 2.0f * nearPlane / width;
		R.M[1][0] = 0.0f;
		R.M[2][0] = (left + right) / width;
		R.M[3][0] = 0.0f;
		R.M[0][1] = 0.0f;
		R.M[1][1] = 2.0f * nearPlane / invheight;
		R.M[2][1] = (top + bottom) / invheight;
		R.M[3][1] = 0.0f;
		R.M[0][2] = 0.0f;
		R.M[1][2] = 0.0f;
		R.M[2][2] = -(nearPlane + farPlane) / clip;
		R.M[3][2] = -2.0f * nearPlane * farPlane / clip;
		R.M[0][3] = 0.0f;
		R.M[1][3] = 0.0f;
		R.M[2][3] = -1.0f;
		R.M[3][3] = 0.0f;
		return R;
	}

	// Ортографическая проекция (параллельное проектирование)
	static Matrix Ortho(float left, float right, float bottom, float top, float nearPlane, float farPlane)
	{
		float width = right - left;
		float invheight = top - bottom;
		float clip = farPlane - nearPlane;
		Matrix R;
		R.M[0][0] = 2.0f / width;
		R.M[1][0] = 0.0f;
		R.M[2][0] = 0.0f;
		R.M[3][0] = -(left + right) / width;
		R.M[0][1] = 0.0f;
		R.M[1][1] = 2.0f / invheight;
		R.M[2][1] = 0.0f;
		R.M[3][1] = -(top + bottom) / invheight;
		R.M[0][2] = 0.0f;
		R.M[1][2] = 0.0f;
		R.M[2][2] = -2.0f / clip;
		R.M[3][2] = -(nearPlane + farPlane) / clip;
		R.M[0][3] = 0.0f;
		R.M[1][3] = 0.0f;
		R.M[2][3] = 0.0f;
		R.M[3][3] = 1.0f;
		return R;
	}

	// Изометрическая параллельная проекция
	static Matrix IsometricProjection(float left, float right, float bottom, float top, float nearPlane, float farPlane)
	{
		float angleX = -35.264f * (M_PI / 180.0f);
		float sinX = sin(angleX);
		float cosX = cos(angleX);

		float angleY = 45.0f * (M_PI / 180.0f);
		float sinY = sin(angleY);
		float cosY = cos(angleY);

		Matrix ortho = Ortho(left, right, bottom, top, nearPlane, farPlane);

		Matrix Rx;
		Rx.M[0][0] = 1.0f; Rx.M[0][1] = 0.0f;   Rx.M[0][2] = 0.0f;    Rx.M[0][3] = 0.0f;
		Rx.M[1][0] = 0.0f; Rx.M[1][1] = cosX;   Rx.M[1][2] = sinX;    Rx.M[1][3] = 0.0f;
		Rx.M[2][0] = 0.0f; Rx.M[2][1] = -sinX;  Rx.M[2][2] = cosX;    Rx.M[2][3] = 0.0f;
		Rx.M[3][0] = 0.0f; Rx.M[3][1] = 0.0f;   Rx.M[3][2] = 0.0f;    Rx.M[3][3] = 1.0f;

		Matrix Ry;
		Ry.M[0][0] = cosY;  Ry.M[0][1] = 0.0f; Ry.M[0][2] = -sinY; Ry.M[0][3] = 0.0f;
		Ry.M[1][0] = 0.0f;  Ry.M[1][1] = 1.0f; Ry.M[1][2] = 0.0f;  Ry.M[1][3] = 0.0f;
		Ry.M[2][0] = sinY;  Ry.M[2][1] = 0.0f; Ry.M[2][2] = cosY;  Ry.M[2][3] = 0.0f;
		Ry.M[3][0] = 0.0f;  Ry.M[3][1] = 0.0f; Ry.M[3][2] = 0.0f;  Ry.M[3][3] = 1.0f;

		return ortho * Rx * Ry;
	}

	// Диметрическая параллельная проекция
	static Matrix DimetricProjection(float left, float right, float bottom, float top, float nearPlane, float farPlane)
	{
		float angleX = -20.0f * (M_PI / 180.0f);
		float angleY = 45.0f * (M_PI / 180.0f);
		float sinX = sin(angleX);
		float cosX = cos(angleX);
		float sinY = sin(angleY);
		float cosY = cos(angleY);

		Matrix ortho = Ortho(left, right, bottom, top, nearPlane, farPlane);

		Matrix Rx;
		Rx.M[0][0] = 1.0f; Rx.M[0][1] = 0.0f;   Rx.M[0][2] = 0.0f;    Rx.M[0][3] = 0.0f;
		Rx.M[1][0] = 0.0f; Rx.M[1][1] = cosX;   Rx.M[1][2] = sinX;    Rx.M[1][3] = 0.0f;
		Rx.M[2][0] = 0.0f; Rx.M[2][1] = -sinX;  Rx.M[2][2] = cosX;    Rx.M[2][3] = 0.0f;
		Rx.M[3][0] = 0.0f; Rx.M[3][1] = 0.0f;   Rx.M[3][2] = 0.0f;    Rx.M[3][3] = 1.0f;

		Matrix Ry;
		Ry.M[0][0] = cosY;  Ry.M[0][1] = 0.0f; Ry.M[0][2] = -sinY; Ry.M[0][3] = 0.0f;
		Ry.M[1][0] = 0.0f;  Ry.M[1][1] = 1.0f; Ry.M[1][2] = 0.0f;  Ry.M[1][3] = 0.0f;
		Ry.M[2][0] = sinY;  Ry.M[2][1] = 0.0f; Ry.M[2][2] = cosY;  Ry.M[2][3] = 0.0f;
		Ry.M[3][0] = 0.0f;  Ry.M[3][1] = 0.0f; Ry.M[3][2] = 0.0f;  Ry.M[3][3] = 1.0f;

		return ortho * Rx * Ry;
	}

	// Триметрическая параллельная проекция
	static Matrix TrimetricProjection(float left, float right, float bottom, float top, float nearPlane, float farPlane)
	{
		float angleX = -30.0f * (M_PI / 180.0f);
		float angleY = 40.0f * (M_PI / 180.0f);
		float sinX = sin(angleX);
		float cosX = cos(angleX);
		float sinY = sin(angleY);
		float cosY = cos(angleY);

		Matrix ortho = Ortho(left, right, bottom, top, nearPlane, farPlane);

		Matrix Rx;
		Rx.M[0][0] = 1.0f; Rx.M[0][1] = 0.0f;   Rx.M[0][2] = 0.0f;    Rx.M[0][3] = 0.0f;
		Rx.M[1][0] = 0.0f; Rx.M[1][1] = cosX;   Rx.M[1][2] = sinX;    Rx.M[1][3] = 0.0f;
		Rx.M[2][0] = 0.0f; Rx.M[2][1] = -sinX;  Rx.M[2][2] = cosX;    Rx.M[2][3] = 0.0f;
		Rx.M[3][0] = 0.0f; Rx.M[3][1] = 0.0f;   Rx.M[3][2] = 0.0f;    Rx.M[3][3] = 1.0f;

		Matrix Ry;
		Ry.M[0][0] = cosY;  Ry.M[0][1] = 0.0f; Ry.M[0][2] = -sinY; Ry.M[0][3] = 0.0f;
		Ry.M[1][0] = 0.0f;  Ry.M[1][1] = 1.0f; Ry.M[1][2] = 0.0f;  Ry.M[1][3] = 0.0f;
		Ry.M[2][0] = sinY;  Ry.M[2][1] = 0.0f; Ry.M[2][2] = cosY;  Ry.M[2][3] = 0.0f;
		Ry.M[3][0] = 0.0f;  Ry.M[3][1] = 0.0f; Ry.M[3][2] = 0.0f;  Ry.M[3][3] = 1.0f;

		return ortho * Rx * Ry;
	}
	friend class Vector;
};

#endif // MATRIX_H
