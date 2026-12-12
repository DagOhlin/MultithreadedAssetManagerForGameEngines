#include "mesh.hpp"

VertexBuffer &Mesh::GetVertexBuffer()
{
    return this->vertexBuffer;
}

IndexBuffer &Mesh::GetIndexBuffer()
{
    return this->indexBuffer;
}
