#pragma once
#include "meshLoader.hpp"

class GLTFLoader : public MeshLoader
{
public:
    GLTFLoader() = default;
    ~GLTFLoader() = default;

    virtual void LoadMesh(std::filesystem::path path, Mesh &returnMesh) override;
};