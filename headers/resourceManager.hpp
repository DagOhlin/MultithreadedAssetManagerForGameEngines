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
    MESH,
    AUDIO
};

struct AssetLocation
{
    std::string assetDisplayName;
    GUID  guid;
    AssetType assetType;
    std::string packagePath;      
    zip_uint64_t indexInPackage;  
    zip_uint64_t size; 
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
    void runPackager();
    
};
