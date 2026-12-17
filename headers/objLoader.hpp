#pragma once
#include "meshLoader.hpp"

class ObjLoader : public MeshLoader
{
public:
    void LoadMesh(std::filesystem::path path, MeshData &returnMesh) override;
};