#include "resourceManager.hpp"

namespace fs = std::filesystem;

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
}

void ResourceManager::Initialize()
{
    this->packPackage();
    this->readAndLogAllPackages();
}

void ResourceManager::ShutDown()
{
}

Texture *ResourceManager::LoadTexture(GUID guid)
{
    return nullptr;
}

Mesh *ResourceManager::LoadMesh(GUID guid)
{
    return nullptr;
}

void ResourceManager::readAndLogAllPackages()
{
    for (auto& entry : std::filesystem::directory_iterator(PACKAGE_DIR))
    {
        if (entry.path().extension() != ".zip") continue;
        std::string packagePath = entry.path().string();
        std::cout << packagePath << std::endl;
        
    }
}

void ResourceManager::packPackage()
{
    

}
