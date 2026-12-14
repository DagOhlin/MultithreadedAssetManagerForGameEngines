#pragma once

#include <unordered_map>

#include "common.hpp"
#include "mesh.hpp"
#include "texture.hpp"

#include "guidGenerator.hpp"

class ResourceManager
{
public:
    ResourceManager();
    ~ResourceManager();

    void Initialize();
    void ShutDown();

    Texture *LoadTexture(GE_GUID guid);
    Mesh *LoadMesh(GE_GUID guid);

private:
    std::unordered_map<GE_GUID, Mesh *> meshLibrary;
    std::unordered_map<GE_GUID, Texture *> textureLibrary;
};
