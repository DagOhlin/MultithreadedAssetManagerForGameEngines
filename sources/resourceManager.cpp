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
    this->packPackage("testpackfolder", "testpack");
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

void ResourceManager::packPackage(std::string folderName, std::string packageName)
{
    std::string path = std::string(PACKAGE_DIR) + folderName + std::string("/");
    std::string zipPath = std::string(PACKAGE_DIR) + packageName + ".zip";
    int err = 0;
    zip_t* za = zip_open(zipPath.c_str(), ZIP_CREATE | ZIP_TRUNCATE, &err);
    if (!za) { std::cerr << "Could not create " << zipPath << '\n'; return; }
    json header = json::array();

    for (auto& entry : std::filesystem::directory_iterator(path))
    {
        if (!entry.is_regular_file()) continue;
        

        std::string fileExtension = entry.path().extension().string();
        std::string type;
        if (fileExtension == ".mesh")
        {
            type = "Mesh";
        }
        else if (fileExtension == ".texture")
        {
            type = "Texture";
        }
        else if(fileExtension == ".audio"){
            type = "Audio";
        }
        else{
            continue;
        }
        std::string name = entry.path().filename().string();
        
        zip_source_t* src = zip_source_file(za, entry.path().string().c_str(), 0, 0);
        if (!src) { std::cerr << "Can't read " << name << ": " << zip_strerror(za) << '\n'; continue; }

        zip_int64_t index = zip_file_add(za, name.c_str(), src, ZIP_FL_OVERWRITE);

        std::string tempGUID = "123";

        header.push_back({
            {"guid",  tempGUID},
            {"index", index},
            {"name",  name},
            {"size",  fs::file_size(entry.path())},
            {"type",  type}
        });
    }

    std::string headerText = header.dump(2);
    zip_source_t* hsrc = zip_source_buffer(za, headerText.data(), headerText.size(), 0);
    if (zip_file_add(za, "header.json", hsrc, ZIP_FL_OVERWRITE) < 0) zip_source_free(hsrc);

    if (zip_close(za) != 0)
    {
        std::cerr << "Failed to write " << packageName << ": " << zip_strerror(za) << '\n';
        zip_discard(za);
        return;
    }
    std::cout << "Packed " << header.size() << " assets into " << packageName << '\n';
    
    return; 
}
