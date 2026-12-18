#pragma once

#include "guidGenerator.hpp"
#include "transform.hpp"

class GameObject
{
public:
    GameObject() = default;
    ~GameObject() = default;

    GEGUID mesh;
    GEGUID texture;

    Transform transform;
};