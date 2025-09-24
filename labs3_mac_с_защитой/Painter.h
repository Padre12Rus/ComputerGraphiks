#ifndef PAINTER_H
#define PAINTER_H

#include "Frame.h"
#include "Transform.h"
#include <cmath>
#include <vector>
#include <cstdlib>

class Painter
{
public:
    // Параметры положения и размеров (примерные)
    float sun_x = 100.0f;
    float sun_y = 100.0f;
    float sun_r = 40.0f;

    float planet_x = 400.0f;
    float planet_y = 300.0f;
    float planet_r = 80.0f;

    float moon_r = 20.0f;

    float moon_angle = 0.0f;
    float orbit_var = 0.0f;

    // Средний радиус орбиты Луны
    float moon_orbit_base = 120.0f;
    // Амплитуда "дыхания" (±)
    float moon_orbit_amp = 10.0f;

    // Параметры для комет
    struct Comet {
        float x, y;
        float vx, vy;
        float life;
        float maxLife;
        float radius;
        COLOR color;
        
        Comet() : x(0), y(0), vx(0), vy(0), life(0), maxLife(10.0f), radius(3.0f) {
            color = COLOR(200, 200, 255, 255);
        }
    };
    
    std::vector<Comet> comets;

    // Метод рисования
    void Draw(Frame& frame)
    {
        // 1) Считаем плавный радиус орбиты Луны
        float moon_orbit_r = moon_orbit_base + moon_orbit_amp * sinf(orbit_var);

        // Координаты Луны №1 (исходная)
        float mx = planet_x + moon_orbit_r * cosf(moon_angle);
        float my = planet_y + moon_orbit_r * sinf(moon_angle);
        // Координаты Луны №2 (с другой стороны орбиты)
        float mx2 = planet_x + moon_orbit_r * cosf(moon_angle + M_PI);
        float my2 = planet_y + moon_orbit_r * sinf(moon_angle + M_PI);
        float moon_r2 = moon_r * 1.0f;

        // 2) Заливаем фон (тёмно-серый)
        FillBackground(frame, COLOR(30, 30, 30, 255));

        // 3) Солнце — жёлтый круг с градиентом
        DrawSunWithGradient(frame, (int)sun_x, (int)sun_y, (int)sun_r);

        // 4) Земля с шейдером (освещение от Солнца + затмение Луной/Лунами)
        DrawEarthWithShader(frame,
            planet_x, planet_y, planet_r,
            sun_x, sun_y,
            mx, my, moon_r,
            mx2, my2, moon_r2);

        // 5) Луна №1 с шейдером (освещение от Солнца + затмение Землёй)
        DrawMoonWithShader(frame,
            mx, my, moon_r,
            sun_x, sun_y,
            planet_x, planet_y, planet_r);

        // 5b) Луна №2 с шейдером (освещение от Солнца + затмение Землёй)
        DrawMoonWithShader(frame,
            mx2, my2, moon_r2,
            sun_x, sun_y,
            planet_x, planet_y, planet_r);

        // 6) Обновляем и рисуем кометы
        UpdateAndDrawComets(frame);

        // 7) Обновляем углы анимации
        moon_angle += 0.01f;
        if (moon_angle > 2.0f * M_PI) {
            moon_angle -= 2.0f * M_PI;
        }
        orbit_var += 0.02f;
    }

private:
    //-------------------------------------------------------------------------
    //  ЗАЛИВКА ФОНА
    //-------------------------------------------------------------------------
    void FillBackground(Frame& frame, COLOR color)
    {
        frame.Clear(color);
    }

    //-------------------------------------------------------------------------
    //  Рисование Солнца с градиентом
    //-------------------------------------------------------------------------
    void DrawSunWithGradient(Frame& frame, int cx, int cy, int r)
    {
        COLOR centerColor(255, 255, 0, 255);    // Жёлтый центр
        COLOR edgeColor(255, 128, 0, 255);      // Оранжевый край
        frame.FillCircleGradient(cx, cy, r, centerColor, edgeColor);
    }

    //-------------------------------------------------------------------------
    //  ШЕЙДЕР ДЛЯ ЗЕМЛИ:
    //  Рисуем освещение (от Солнца), плюс затмение от Луны
    //-------------------------------------------------------------------------
    void DrawEarthWithShader(Frame& frame,
        float cx, float cy, float radius,
        float sunx, float suny,
        float moonx1, float moony1, float moonr1,
        float moonx2, float moony2, float moonr2)
    {
        int left = (int)(cx - radius);
        int right = (int)(cx + radius);
        int top = (int)(cy - radius);
        int bottom = (int)(cy + radius);

        // Проверка: любая из Лун «между» Солнцем и Землёй?
        bool canEclipse1 = CheckMoonBetweenSunAndPlanet(sunx, suny,
            moonx1, moony1,
            cx, cy);
        bool canEclipse2 = CheckMoonBetweenSunAndPlanet(sunx, suny,
            moonx2, moony2,
            cx, cy);

        for (int py = top; py <= bottom; py++) {
            for (int px = left; px <= right; px++) {
                float dx = px - cx;
                float dy = py - cy;
                float dist2 = dx * dx + dy * dy;
                if (dist2 <= radius * radius)
                {
                    // (A) Освещение от Солнца
                    float colorFactor = ComputeLighting(px, py, cx, cy, sunx, suny);

                    // Базовый цвет Земли
                    COLOR baseColor(0, 85, 165, 255);
                    // Освещённый цвет
                    COLOR color;
                    color.RED = (unsigned char)(baseColor.RED * colorFactor);
                    color.GREEN = (unsigned char)(baseColor.GREEN * colorFactor);
                    color.BLUE = (unsigned char)(baseColor.BLUE * colorFactor);
                    color.ALPHA = 255;

                    // (B) Если затмение возможно, проверяем тень от любой из Лун
                    if (canEclipse1 || canEclipse2) {
                        bool inShadow = false;
                        if (canEclipse1) {
                            inShadow = inShadow || IsInMoonShadow(px, py,
                                sunx, suny,
                                moonx1, moony1, moonr1);
                        }
                        if (!inShadow && canEclipse2) {
                            inShadow = inShadow || IsInMoonShadow(px, py,
                                sunx, suny,
                                moonx2, moony2, moonr2);
                        }
                        if (inShadow) {
                            // Затемняем пиксель, например, на 50%
                            color.RED = (unsigned char)(color.RED * 0.5f);
                            color.GREEN = (unsigned char)(color.GREEN * 0.5f);
                            color.BLUE = (unsigned char)(color.BLUE * 0.5f);
                        }
                    }
                    frame.SetPixel(px, py, color);
                }
            }
        }
    }

    //-------------------------------------------------------------------------
    //  ШЕЙДЕР ДЛЯ ЛУНЫ:
    //  Рисуем освещение (от Солнца), плюс затмение от Земли (лунное затмение)
    //-------------------------------------------------------------------------
    void DrawMoonWithShader(Frame& frame,
        float cx, float cy, float radius,
        float sunx, float suny,
        float earthx, float earthy, float earthr)
    {
        int left = (int)(cx - radius);
        int right = (int)(cx + radius);
        int top = (int)(cy - radius);
        int bottom = (int)(cy + radius);

        // Проверка: Земля «между» Солнцем и Луной?
        bool canEclipse = CheckPlanetBetweenSunAndMoon(sunx, suny,
            earthx, earthy,
            cx, cy);

        for (int py = top; py <= bottom; py++) {
            for (int px = left; px <= right; px++) {
                float dx = px - cx;
                float dy = py - cy;
                float dist2 = dx * dx + dy * dy;
                if (dist2 <= radius * radius)
                {
                    // (A) Освещение от Солнца
                    float colorFactor = ComputeLighting(px, py, cx, cy, sunx, suny);

                    // Базовый цвет Луны
                    COLOR baseColor(120, 120, 120, 255);
                    // Освещённый цвет
                    COLOR color;
                    color.RED = (unsigned char)(baseColor.RED * colorFactor);
                    color.GREEN = (unsigned char)(baseColor.GREEN * colorFactor);
                    color.BLUE = (unsigned char)(baseColor.BLUE * colorFactor);
                    color.ALPHA = 255;

                    // (B) Если земля заслоняет (лунное затмение), проверим тень
                    if (canEclipse) {
                        bool inShadow = IsInPlanetShadow(px, py,
                            sunx, suny,
                            earthx, earthy, earthr);
                        if (inShadow) {
                            // Затемняем на 50%
                            color.RED = (unsigned char)(color.RED * 0.5f);
                            color.GREEN = (unsigned char)(color.GREEN * 0.5f);
                            color.BLUE = (unsigned char)(color.BLUE * 0.5f);
                        }
                    }
                    frame.SetPixel(px, py, color);
                }
            }
        }
    }

    //-------------------------------------------------------------------------
    //  Обновление и рисование комет
    //-------------------------------------------------------------------------
    void UpdateAndDrawComets(Frame& frame)
    {
        // Добавляем новые кометы случайно
        if (rand() % 200 == 0) {
            Comet newComet;
            newComet.x = -50.0f;
            newComet.y = 100.0f + (rand() % 400);
            newComet.vx = 20.0f + (rand() % 30);
            newComet.vy = (rand() % 20) - 10;
            newComet.life = 0.0f;
            newComet.maxLife = 8.0f + (rand() % 5);
            comets.push_back(newComet);
        }

        // Обновляем существующие кометы
        for (auto it = comets.begin(); it != comets.end();) {
            it->x += it->vx * 0.016f; // 60 FPS
            it->y += it->vy * 0.016f;
            it->life += 0.016f;

            if (it->life >= it->maxLife || it->x > frame.getWidth() + 50) {
                it = comets.erase(it);
            } else {
                // Рисуем комету с хвостом
                DrawComet(frame, *it);
                ++it;
            }
        }
    }

    //-------------------------------------------------------------------------
    //  Рисование кометы с хвостом
    //-------------------------------------------------------------------------
    void DrawComet(Frame& frame, const Comet& comet)
    {
        // Хвост кометы
        int tailLength = 15;
        for (int i = 1; i <= tailLength; i++) {
            float t = (float)i / tailLength;
            float tailX = comet.x - comet.vx * t * 0.5f;
            float tailY = comet.y - comet.vy * t * 0.5f;
            
            COLOR tailColor = comet.color;
            tailColor.ALPHA = (unsigned char)(255 * (1.0f - t) * 0.7f);
            
            frame.FillCircle((int)tailX, (int)tailY, (int)(comet.radius * (1.0f - t)), tailColor);
        }

        // Ядро кометы
        frame.FillCircle((int)comet.x, (int)comet.y, (int)comet.radius, comet.color);
    }

    //-------------------------------------------------------------------------
    //  (A) Вычислить фактор освещённости (dot-нормаль c направлением на Солнце)
    //-------------------------------------------------------------------------
    float ComputeLighting(int px, int py, float cx, float cy,
        float sunx, float suny)
    {
        float dx = px - cx;
        float dy = py - cy;
        float lenN = sqrtf(dx * dx + dy * dy);
        if (lenN < 1e-5f) lenN = 1.0f;

        float sx = sunx - (cx + dx);
        float sy = suny - (cy + dy);
        float lenS = sqrtf(sx * sx + sy * sy);
        if (lenS < 1e-5f) lenS = 1.0f;

        float dot = (dx * sx + dy * sy) / (lenN * lenS);
        if (dot < 0.f) dot = 0.f;
        if (dot > 1.f) dot = 1.f;
        return dot;
    }

    //-------------------------------------------------------------------------
    //  (B) Проверяем, закрывает ли луч Sun->(px,py) диск Луны  (солнечное затмение)
    //-------------------------------------------------------------------------
    bool IsInMoonShadow(int px, int py,
        float sunx, float suny,
        float moonx, float moony, float moonr)
    {
        // Луч: S + t*(P-S), 0<=t<=1
        float rx = px - sunx;
        float ry = py - suny;
        float Rlen2 = rx * rx + ry * ry;
        if (Rlen2 < 1e-12f) return false;

        float mx = moonx - sunx;
        float my = moony - suny;

        float dot = mx * rx + my * ry;
        float t = dot / Rlen2;
        if (t < 0.f || t>1.f) return false;

        float cx = t * rx;
        float cy = t * ry;
        float dx = cx - mx;
        float dy = cy - my;
        float dist2 = dx * dx + dy * dy;
        return (dist2 <= moonr * moonr);
    }

    //-------------------------------------------------------------------------
    //  (C) Проверка, что Луна реально «между» Солнцем и Землёй
    //-------------------------------------------------------------------------
    bool CheckMoonBetweenSunAndPlanet(float sunx, float suny,
        float moonx, float moony,
        float planetx, float planety)
    {
        float d_sun_planet = Distance(sunx, suny, planetx, planety);
        float d_sun_moon = Distance(sunx, suny, moonx, moony);

        if (d_sun_moon >= d_sun_planet) {
            // Луна дальше, не может заслонять
            return false;
        }
        // Проверяем направление векторов
        float dxSM = moonx - sunx;
        float dySM = moony - suny;
        float dxMP = planetx - moonx;
        float dyMP = planety - moony;
        float dot = dxSM * dxMP + dySM * dyMP;
        return (dot > 0.0f);
    }

    //-------------------------------------------------------------------------
    //  (D) Лунное затмение: закрывает ли луч Sun->(px,py) диск Земли?
    //-------------------------------------------------------------------------
    bool IsInPlanetShadow(int px, int py,
        float sunx, float suny,
        float earthx, float earthy, float earthr)
    {
        // Луч: S + t*(P-S), 0<=t<=1
        float rx = px - sunx;
        float ry = py - suny;
        float Rlen2 = rx * rx + ry * ry;
        if (Rlen2 < 1e-12f) return false;

        float mx = earthx - sunx;
        float my = earthy - suny;

        float dot = mx * rx + my * ry;
        float t = dot / Rlen2;
        if (t < 0.f || t>1.f) return false;

        float cx = t * rx;
        float cy = t * ry;
        float dx = cx - mx;
        float dy = cy - my;
        float dist2 = dx * dx + dy * dy;
        return (dist2 <= earthr * earthr);
    }

    //-------------------------------------------------------------------------
    //  (E) Проверка, что Земля «между» Солнцем и Луной (лунное затмение)
    //-------------------------------------------------------------------------
    bool CheckPlanetBetweenSunAndMoon(float sunx, float suny,
        float earthx, float earthy,
        float moonx, float moony)
    {
        float d_sun_moon = Distance(sunx, suny, moonx, moony);
        float d_sun_earth = Distance(sunx, suny, earthx, earthy);

        if (d_sun_earth >= d_sun_moon) {
            // Земля дальше, не может заслонять Луну
            return false;
        }
        // Проверяем направление
        float dxSE = earthx - sunx;
        float dySE = earthy - suny;
        float dxEM = moonx - earthx;
        float dyEM = moony - earthy;
        float dot = dxSE * dxEM + dySE * dyEM;
        return (dot > 0.0f);
    }

    //-------------------------------------------------------------------------
    //  Вспомогательная функция расстояния
    //-------------------------------------------------------------------------
    float Distance(float x1, float y1, float x2, float y2)
    {
        float dx = x2 - x1;
        float dy = y2 - y1;
        return sqrtf(dx * dx + dy * dy);
    }
};

#endif // PAINTER_H
