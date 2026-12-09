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
    this->runPackager();
    this->readAndLogAllPackages();
}

void ResourceManager::ShutDown()
{
}

Texture *ResourceManager::LoadTexture(GUID guid)
{
    auto textureLibIterator = textureLibrary.find(guid);
    if (textureLibIterator != textureLibrary.end())
    {
        return textureLibIterator->second;
    }

    auto locationIterator = assetInPackageLocations.find(guid);
    if (locationIterator != assetInPackageLocations.end())
    {
       
    }
}

Mesh *ResourceManager::LoadMesh(GUID guid)
{
    auto meshLibIterator = meshLibrary.find(guid);
    if (meshLibIterator != meshLibrary.end())
    {
        return meshLibIterator->second;
    }

}

void ResourceManager::readAndLogAllPackages()
{
    for (auto& entry : std::filesystem::directory_iterator(PACKAGE_DIR))
    {
        if (entry.path().extension() != ".zip") continue;
        std::string packagePath = entry.path().string();

        
        int err = 0;
        zip_t* za = zip_open(packagePath.c_str(), ZIP_RDONLY, &err);
        if (!za) { std::cerr << "Could not open " << packagePath << '\n'; continue; }

        zip_stat_t st;
        if (zip_stat(za, "header.json", 0, &st) != 0)
        {
            std::cerr << packagePath << " has no header, skipping\n";
            zip_close(za);
            continue;
        }

        zip_file_t* zf = zip_fopen(za, "header.json", 0);
        if (!zf) { std::cerr << "Could not open header in " << packagePath << '\n'; zip_close(za); continue; }

        std::string headerText(st.size, '\0');
        zip_int64_t bytesRead = zip_fread(zf, headerText.data(), st.size);
        zip_fclose(zf);
        zip_close(za);
        
        try
        {
            json header = json::parse(headerText);
            std::cout << "Package " << packagePath << '\n';

            for (auto& asset : header)
            {
                AssetLocation location;
                location.guid = asset["guid"];
                location.assetDisplayName = asset["name"];
                location.indexInPackage = asset["index"];
                location.size = asset["size"];
                location.packagePath = packagePath;

                std::string type = asset["type"];
                if      (type == "Mesh")    location.assetType = MESH;
                else if (type == "Texture") location.assetType = TEXTURE;
                else if (type == "Audio")   location.assetType = AUDIO;
                else { std::cerr << "  unknown type " << type << " for " << location.assetDisplayName << '\n'; continue; }

                // dup check
                auto existing = assetInPackageLocations.find(location.guid);
                if (existing != assetInPackageLocations.end())
                {
                    std::cerr << "  WARNING: GUID already in map something is wrong skipping\n";
                    continue;
                }

                assetInPackageLocations[location.guid] = location;
                std::cout << "  " << location.guid << "  " << type << "  " << location.assetDisplayName
                          << "  (" << location.size << " bytes, index " << location.indexInPackage << ")\n";
            }
        }
        catch (json::exception& e)
        {
            std::cerr << "Bad header in " << packagePath << ": " << e.what() << '\n';
        }
    
        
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

        std::string tempGUID = "123"; // this does not work
        static int i = 0;
        i++;
        header.push_back({
            {"guid",  i},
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

void ResourceManager::runPackager()
{
    std::string answer;
    std::cout << "Do you want to create packages? (yes/no): ";
    std::getline(std::cin, answer);

    if (answer == "yes")
    {
        for (;;)
        {
            std::string folderName, packageName;

            std::cout << "Folder to pack (or 'done'): ";
            std::getline(std::cin, folderName);
            if (folderName == "done") break;

            std::cout << "Package name: ";
            std::getline(std::cin, packageName);

            this->packPackage(folderName, packageName);
        }
    }
}
