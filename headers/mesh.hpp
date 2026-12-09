#pragma once

#include <vector>

struct Vertex
{
    float pos[3];
    float normal[3];
    float uv[2];
};

class Mesh
{
public:
    Mesh() = default;
    ~Mesh() = default;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    // Buffers
};
