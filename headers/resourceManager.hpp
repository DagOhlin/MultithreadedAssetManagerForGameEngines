#pragma once

#include <unordered_map>
#include <zip.h>
#include <filesystem>
#include <sstream>

#include "common.hpp"
#include "mesh.hpp"
#include "texture.hpp"
#include "json.hpp"

using json = nlohmann::json;


#include "guidGenerator.hpp"

enum AssetType{
    TEXTURE,
    MESH
};

struct AssetLocation
{
    std::string assetDisplayName;
    GUID  guid;
    AssetType assetType;
};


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
    std::unordered_map<GUID, AssetLocation> assetInPackageLocations;

    void readAndLogAllPackages();
    void packPackage(std::string folderName, std::string packageName);
};
