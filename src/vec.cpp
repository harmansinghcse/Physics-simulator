#include <cmath>
#include "vec.h"

vec::vec() : x(0), y(0), z(0) {}

vec::vec(float x, float y, float z) : x(x), y(y), z(z) {}

vec vec::operator+(vec other)
{
    return vec(x + other.x, y + other.y, z + other.z);
}

vec vec::operator-(vec other)
{
    return vec(x - other.x, y - other.y, z - other.z);
}

vec vec::operator*(float m)
{
    return vec(x * m, y * m, z * m);
}

vec vec::operator/(float m)
{
    return vec(x / m, y / m, z / m);
}

float vec::dist()
{
    return sqrt(x * x + y * y + z * z);
}

float vec::dist(vec other)
{
    vec c = *this - other;
    return c.dist();
}

vec vec::unit()
{
    float magnitude = dist();

    if (magnitude < 1e-6f)
        return vec(0, 0, 0);

    return *this / magnitude;
}

float vec::dot(vec other)
{
    return x * other.x + y * other.y + z * other.z;
}