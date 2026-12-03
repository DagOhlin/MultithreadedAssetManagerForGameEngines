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

    Texture *LoadTexture(GUID guid);
    Mesh *LoadMesh(GUID guid);

private:
    std::unordered_map<GUID, Mesh *> meshLibrary;
    std::unordered_map<GUID, Texture *> textureLibrary;
};
