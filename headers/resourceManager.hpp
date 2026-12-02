#pragma once


#include <unordered_map>

#include "common.hpp"
#include "mesh.hpp"
#include "texture.hpp"


class ResourceManager
{
private:
    /* data */
public:
    ResourceManager(/* args */);
    ~ResourceManager();

    void Initialize();
    void ShutDown();

    Texture* LoadTexture(uint32_t GUID);
    Mesh* LoadMesh(uint32_t GUID);


};

