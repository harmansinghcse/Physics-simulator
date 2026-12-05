#pragma once
class vec
{

public:
    // coordinates
    float x;
    float y;
    float z;

    // default constructor
    vec();

    // constructors
    vec(float x, float y, float z);

    // vector addition
    vec operator+(vec other);

    // vec subraction
    vec operator-(vec other);

    // vector scalar multiplication
    vec operator*(float m);

    // vector division
    vec operator/(float m);

    // vec distance/mag
    float dist(vec other);
    float dist();

    // unit vector
    vec unit();

    // dot product
    float dot(vec other);
};