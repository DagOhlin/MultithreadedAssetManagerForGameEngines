#pragma once

#include <vector>
#include "vertexBuffer.hpp"
#include "indexBuffer.hpp"

struct GEMeshHeader// this is for the GEMESH file 
{
    uint32_t vertexCount;
    uint32_t indexCount;
};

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
    VertexBuffer &GetVertexBuffer();
    IndexBuffer &GetIndexBuffer();

private:
    VertexBuffer vertexBuffer;
    IndexBuffer indexBuffer;
};
