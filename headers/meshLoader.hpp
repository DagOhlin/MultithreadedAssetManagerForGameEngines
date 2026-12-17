#pragma once

#include <filesystem>

#include "mesh.hpp"

class MeshLoader
{
public:
    MeshLoader() = default;
    ~MeshLoader() = default;

    virtual void LoadMesh(std::filesystem::path path, MeshData &returnMesh) = 0;
};