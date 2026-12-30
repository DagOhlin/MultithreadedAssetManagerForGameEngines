#pragma once

#include <unordered_map>
#include <zip.h>
#include <filesystem>
#include <sstream>

#include "common.hpp"
#include "mesh.hpp"
#include "texture.hpp"
#include "json.hpp"
#include "poolAllocator.hpp"
#include "gltfLoader.hpp"
#include "textureLoader.hpp"
#include "objLoader.hpp"
#include "memoryPoolVisualizer.hpp"

#include "musicTrack.hpp"

using json = nlohmann::json;

#include "guidGenerator.hpp"

enum AssetType
{
    TEXTURE,
    MESH,
    AUDIO
};

struct AssetLocation
{
    std::string assetDisplayName;
    GEGUID guid;
    AssetType assetType;
    std::string packagePath;
    zip_uint64_t indexInPackage;
    zip_uint64_t size;
    std::string filePath; // only used music
};

class ResourceManager
{
public:
    ResourceManager();
    ~ResourceManager();

    void Initialize(ID3D11Device *borrowedDevice, bool enableMutexLocks, unsigned int assetCount = 20);
    void ShutDown();

    Texture *LoadTexture(GEGUID guid);
    Mesh *LoadMesh(GEGUID guid);

    void AgeResources();
    std::string GetAssetDisplayName(GEGUID guid);
    void BuildImGuiWidgets();
    void PushSample();
    void DrawHistogram();

    // no, this doesn't load the music file, only a "manager" for streaming from that specific file
    MusicTrack *LoadMusicTrack(GEGUID guid);
    
    void runPackager();
private:
    std::unordered_map<GEGUID, Mesh *>
        meshLibrary;
    std::unordered_map<GEGUID, Texture *> textureLibrary;
    std::unordered_map<GEGUID, MusicTrack *> musicTrackLibrary;
    std::unordered_map<GEGUID, AssetLocation> assetInPackageLocations;
    std::unordered_map<GEGUID, int> timeSinceAccessed;

    PoolAllocator assetPool;
    PoolAllocator dataPool;
    GLTFLoader gltfLoader;
    ObjLoader objLoader;
    TextureLoader textureLoader;
    MemoryPoolVisualizer memoryVisualizer;
    float timeReset = 1;

    bool useMutexLocks;
    std::mutex managerMutex;

    ID3D11Device *borrowedDevice;

    void readAndLogAllPackages();
    void packPackage(std::string folderName, std::string packageName);
    
    void *LoadAssetToMemory(AssetLocation assetLocation, AssetType assetType);
    bool MakeSpaceForAssets();
    void RemoveAssetFromMemory(GEGUID guid);
    void *TryAllocateFromPool(PoolAllocator &allocator, unsigned int size, std::string errorMessage = "Failed to allocate");

    void DumpResourcesToConsole();
};

inline ResourceManager resourceManager;