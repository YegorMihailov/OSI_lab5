#include <math.h>

// метод трапеций

float SinIntegral(float A, float B, float e) {
    if (e <= 0.0f) return 0.0f;

    float sign = 1.0f;

    if (A > B) {
        float tmp = A;
        A = B;
        B = tmp;
        sign = -1.0f;
    }

    float sum = 0.0f;

    for (float x = A; x < B; x += e) {
        float next = (x + e < B) ? (x + e) : B;
        float step = next - x;

        sum += (sinf(x) + sinf(next)) * 0.5f * step;
    }

    return sign * sum;
}

// прямоугольный треугольник

float Square(float A, float B) {
    return (A * B) * 0.5f;
}