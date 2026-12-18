#pragma once

#include <iostream>
#include <string>
#include <cmath>

class Vector3
{
public:
    float x = 0;
    float y = 0;
    float z = 0;

    Vector3() = default;
    ~Vector3() = default;

    Vector3(float x, float y, float z) : x(x), y(y), z(z) {};
    Vector3(float v) : x(v), y(v), z(v) {};

    static Vector3 Zero()
    {
        return Vector3(0, 0, 0);
    }

    static Vector3 One()
    {
        return Vector3(1, 1, 1);
    }

    friend std::ostream &operator<<(std::ostream &out, const Vector3 &v)
    {
        out << "Vector3: {" << std::to_string(v.x) << ", " << std::to_string(v.y) << ", " << std::to_string(v.z) << "}";
        return out;
    }

    Vector3 &operator+=(Vector3 const &other)
    {
        this->x += other.x;
        this->y += other.y;
        this->z += other.z;
        return *this;
    }

    Vector3 &operator-=(Vector3 const &other)
    {
        this->x -= other.x;
        this->y -= other.y;
        this->z -= other.z;
        return *this;
    }

    Vector3 &operator*=(Vector3 const &other)
    {
        this->x *= other.x;
        this->y *= other.y;
        this->z *= other.z;
        return *this;
    }

    Vector3 &operator*=(float const &scalar)
    {
        this->x *= scalar;
        this->y *= scalar;
        this->z *= scalar;
        return *this;
    }

    Vector3 &operator/=(Vector3 const &other)
    {
        this->x /= other.x;
        this->y /= other.y;
        this->z /= other.z;
        return *this;
    }

    Vector3 &operator/=(float const &s)
    {
        this->x /= s;
        this->y /= s;
        this->z /= s;
        return *this;
    }

    bool operator!=(Vector3 const &other)
    {
        if (this->x != other.x ||
            this->y != other.y ||
            this->z != other.z)
        {
            return true;
        }

        return false;
    }

    bool operator==(Vector3 const &other)
    {
        if (this->x == other.x &&
            this->y == other.y &&
            this->z == other.z)
        {
            return true;
        }

        return false;
    }

    Vector3 operator+(Vector3 const &other)
    {
        return Vector3(this->x + other.x, this->y + other.y, this->z + other.z);
    }

    Vector3 operator-(Vector3 const &other)
    {
        return Vector3(this->x - other.x, this->y - other.y, this->z - other.z);
    }

    Vector3 operator/(Vector3 const &other)
    {
        return Vector3(this->x / other.x, this->y / other.y, this->z / other.z);
    }

    Vector3 operator/(float const &s)
    {
        return Vector3(this->x / s, this->y / s, this->z / s);
    }

    Vector3 operator*(Vector3 const &other)
    {
        return Vector3(this->x * other.x, this->y * other.y, this->z * other.z);
    }

    Vector3 operator*(float const &scalar)
    {
        return Vector3(this->x * scalar, this->y * scalar, this->z * scalar);
    }

    inline float Length()
    {
        return sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
    }

    inline float LengthSquared()
    {
        return this->x * this->x + this->y * this->y + this->z * this->z;
    }

    inline Vector3 Normalize()
    {
        Vector3 returnValue = *this;

        if (fabs(returnValue.Length()) > 0.0001)
        {
            returnValue = returnValue * (1 / this->Length());
        }

        return returnValue;
    }
};