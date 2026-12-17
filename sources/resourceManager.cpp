#include "resourceManager.hpp"

namespace fs = std::filesystem;

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
}

void ResourceManager::Initialize(ID3D11Device *borrowedDevice)
{
    this->borrowedDevice = borrowedDevice;
    this->assetPool.Initialize((1 << 20) * 4, 100);
    this->runPackager();
    this->readAndLogAllPackages();
}

void ResourceManager::ShutDown()
{
    this->assetPool.Clear();
}

Texture *ResourceManager::LoadTexture(GEGUID guid)
{
    auto textureLibIterator = textureLibrary.find(guid);
    if (textureLibIterator != textureLibrary.end())
        return textureLibIterator->second;

    auto locationIterator = assetInPackageLocations.find(guid);
    if (locationIterator == assetInPackageLocations.end())
        throw std::runtime_error("asset not found in packages");
    if (locationIterator->second.assetType != TEXTURE)
        throw std::runtime_error("GUID is not a texture");

    void *rawAssetData = this->LoadAssetToMemory(locationIterator->second, AssetType::TEXTURE);
    if (!rawAssetData)
        return nullptr;

    auto *h = static_cast<GETextureHeader *>(rawAssetData);
    auto *pixels = reinterpret_cast<unsigned char *>(h + 1);

    Texture *texture = new Texture();
    texture->Initialize(this->borrowedDevice, pixels, h->width, h->height);

    textureLibrary[guid] = texture;
    this->timeSinceAccessed[guid] = 0;
    return texture;
}

Mesh *ResourceManager::LoadMesh(GEGUID guid)
{

    auto meshLibIterator = meshLibrary.find(guid);
    if (meshLibIterator != meshLibrary.end())
    {
        return meshLibIterator->second;
    }
    auto locationIterator = assetInPackageLocations.find(guid);
    void *rawAssetData;
    if (locationIterator == assetInPackageLocations.end())
        throw std::runtime_error("asset not found in packages");
    if (locationIterator->second.assetType != MESH)
        throw std::runtime_error("GUID is not a mesh");
    if (locationIterator != assetInPackageLocations.end())
    {
        rawAssetData = this->LoadAssetToMemory(locationIterator->second, AssetType::MESH);
    }
    else
    {
        throw std::runtime_error("asset not found in packages");
    }

    Mesh *mesh = new Mesh();
    auto *h = static_cast<GEMeshHeader *>(rawAssetData);
    auto *v = reinterpret_cast<Vertex *>(h + 1);
    auto *i = reinterpret_cast<uint32_t *>(v + h->vertexCount);
    mesh->vertices.assign(v, v + h->vertexCount);
    mesh->indices.assign(i, i + h->indexCount);
    meshLibrary[guid] = mesh;
    this->timeSinceAccessed[guid] = 0;

    mesh->GetVertexBuffer().Initialize(this->borrowedDevice, sizeof(Vertex), mesh->vertices.size(), mesh->vertices.data(), false);
    mesh->GetIndexBuffer().Initialize(this->borrowedDevice, mesh->indices.size(), mesh->indices.data());
    return mesh;
}

MusicTrack *ResourceManager::LoadMusicTrack(GEGUID guid)
{
   auto trackIterator = musicTrackLibrary.find(guid);
    if (trackIterator != musicTrackLibrary.end())
        return trackIterator->second;

    auto locationIterator = assetInPackageLocations.find(guid);
    if (locationIterator == assetInPackageLocations.end())
        throw std::runtime_error("asset not found in packages");
    if (locationIterator->second.assetType != AUDIO)
        throw std::runtime_error("GUID is not audio");

    MusicTrack *track = new MusicTrack();
    track->LoadFile(std::string(PACKAGE_DIR) + locationIterator->second.filePath);

    musicTrackLibrary[guid] = track;
    return track;
}

void ResourceManager::readAndLogAllPackages()
{
    for (auto &entry : std::filesystem::directory_iterator(PACKAGE_DIR))
    {
        if (entry.path().extension() != ".zip")
            continue;
        std::string packagePath = entry.path().string();

        int err = 0;
        zip_t *za = zip_open(packagePath.c_str(), ZIP_RDONLY, &err);
        if (!za)
        {
            std::cerr << "Could not open " << packagePath << '\n';
            continue;
        }

        zip_stat_t st;
        if (zip_stat(za, "header.json", 0, &st) != 0)
        {
            std::cerr << packagePath << " has no header, skipping\n";
            zip_close(za);
            continue;
        }

        zip_file_t *zf = zip_fopen(za, "header.json", 0);
        if (!zf)
        {
            std::cerr << "Could not open header in " << packagePath << '\n';
            zip_close(za);
            continue;
        }

        std::string headerText(st.size, '\0');
        zip_int64_t bytesRead = zip_fread(zf, headerText.data(), st.size);
        zip_fclose(zf);
        zip_close(za);

        try
        {
            json header = json::parse(headerText);
            std::cout << "Package " << packagePath << '\n';

            for (auto &asset : header)
            {
                AssetLocation location;
                location.guid = asset["guid"];
                location.assetDisplayName = asset["name"];
                location.indexInPackage = asset["index"];
                location.size = asset["size"];
                location.packagePath = packagePath;
                if (asset.contains("file"))
                    location.filePath = asset["file"];

                std::string type = asset["type"];
                if (type == "Mesh")
                    location.assetType = MESH;
                else if (type == "Texture")
                    location.assetType = TEXTURE;
                else if (type == "Audio")
                    location.assetType = AUDIO;
                else
                {
                    std::cerr << "  unknown type " << type << " for " << location.assetDisplayName << '\n';
                    continue;
                }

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
        catch (json::exception &e)
        {
            std::cerr << "Bad header in " << packagePath << ": " << e.what() << '\n';
        }
    }
}

void ResourceManager::packPackage(std::string folderName, std::string packageName)
{
    std::string path = std::string(PACKAGE_DIR) + folderName + "/";
    std::string zipPath = std::string(PACKAGE_DIR) + packageName + ".zip";
    int err = 0;
    zip_t *za = zip_open(zipPath.c_str(), ZIP_CREATE | ZIP_TRUNCATE, &err);
    if (!za)
    {
        std::cerr << "Could not create " << zipPath << '\n';
        return;
    }

    json header = json::array();
    std::list<std::vector<char>> convertedAssets; // list because for zip close everything really needs to stay in the same place

    for (auto &entry : fs::directory_iterator(path))
    {
        if (!entry.is_regular_file())
            continue;

        std::string fileExtension = entry.path().extension().string();
        std::string name = entry.path().filename().string();
        std::string type;
        zip_source_t *src = nullptr;
        zip_uint64_t size = 0;

        if (fileExtension == ".glb" || fileExtension == ".obj")
        {
            type = "Mesh";
            name = entry.path().stem().string() + ".gemesh";

            MeshLoader *meshLoader;
            if (fileExtension == ".obj")
                meshLoader = &objLoader;
            else
                meshLoader = &gltfLoader;
            Mesh mesh;
            try
            {
                meshLoader->LoadMesh(entry.path(), mesh);
            }
            catch (std::exception &e)
            {
                std::cerr << "Can't convert " << name << ": " << e.what() << '\n';
                continue;
            }

            GEMeshHeader meshHeader{(uint32_t)mesh.vertices.size(), (uint32_t)mesh.indices.size()};
            size_t vertexBytes = mesh.vertices.size() * sizeof(Vertex);
            size_t indexBytes = mesh.indices.size() * sizeof(uint32_t);

            std::vector<char> &out = convertedAssets.emplace_back(sizeof(meshHeader) + vertexBytes + indexBytes);
            memcpy(out.data(), &meshHeader, sizeof(meshHeader));
            memcpy(out.data() + sizeof(meshHeader), mesh.vertices.data(), vertexBytes);
            memcpy(out.data() + sizeof(meshHeader) + vertexBytes, mesh.indices.data(), indexBytes);

            src = zip_source_buffer(za, out.data(), out.size(), 0);
            size = out.size();
        }
        else if (fileExtension == ".jpg" || fileExtension == ".png")
        {
            type = "Texture";
            name = entry.path().stem().string() + ".getex";

            Texture texture;
            try
            {
                textureLoader.LoadTexture(entry.path(), texture);
            }
            catch (std::exception &e)
            {
                std::cerr << "Can't convert " << name << ": " << e.what() << '\n';
                continue;
            }

            GETextureHeader textureHeader{texture.width, texture.height};

            std::vector<char> &out = convertedAssets.emplace_back(sizeof(textureHeader) + texture.textureData.size());
            memcpy(out.data(), &textureHeader, sizeof(textureHeader));
            memcpy(out.data() + sizeof(textureHeader), texture.textureData.data(), texture.textureData.size());

            src = zip_source_buffer(za, out.data(), out.size(), 0);
            size = out.size();
        }
        else if (fileExtension == ".wav")
        {
            zip_uint64_t fileSize = fs::file_size(entry.path());
            header.push_back({{"guid",  GUIDGenerator::GetGUID(name, fileSize)},
                            {"index", 0},
                            {"name",  name},
                            {"size",  fileSize},
                            {"type",  "Audio"},
                            {"file",  folderName + "/" + name}});
            continue;
        }
        else
        {
            continue;
        }

        if (!src)
        {
            std::cerr << "Can't read " << name << ": " << zip_strerror(za) << '\n';
            continue;
        }

        zip_int64_t index = zip_file_add(za, name.c_str(), src, ZIP_FL_OVERWRITE);
        if (index < 0)
        {
            zip_source_free(src);
            std::cerr << "Can't add " << name << '\n';
            continue;
        }

        header.push_back({{"guid", GUIDGenerator::GetGUID(name, size)},
                          {"index", index},
                          {"name", name},
                          {"size", size},
                          {"type", type}});
    }

    std::string headerText = header.dump(2);
    zip_source_t *hsrc = zip_source_buffer(za, headerText.data(), headerText.size(), 0);
    if (zip_file_add(za, "header.json", hsrc, ZIP_FL_OVERWRITE) < 0)
        zip_source_free(hsrc);

    if (zip_close(za) != 0)
    {
        std::cerr << "Failed to write " << packageName << ": " << zip_strerror(za) << '\n';
        zip_discard(za);
        return;
    }
    std::cout << "Packed " << header.size() << " assets into " << packageName << '\n';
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
            if (folderName == "done")
                break;

            std::cout << "Package name: ";
            std::getline(std::cin, packageName);

            this->packPackage(folderName, packageName);
        }
    }
}

void *ResourceManager::LoadAssetToMemory(AssetLocation assetLocation, AssetType assetType)
{
    // this func does not check asset type expected vs incomong at the moment
    void *buffer = assetPool.Allocate((unsigned int)assetLocation.size);
    if (!buffer)
    {
        std::cerr << "No room in pool for " << assetLocation.assetDisplayName << '\n';

        // create a new vector with the loaded resources
        // there could potentially be away to do this faster using ranges in c++23 if we switch to that
        std::vector<GEGUID> allocatedAssets;
        allocatedAssets.reserve(this->timeSinceAccessed.size());

        for (auto keyvalue : this->timeSinceAccessed)
        {
            allocatedAssets.push_back(keyvalue.first);
        }

        // sort the vector based on timesineaccessed
        std::sort(allocatedAssets.begin(), allocatedAssets.end(), [&](GEGUID a, GEGUID b)
                  { return this->timeSinceAccessed[a] < this->timeSinceAccessed[b]; });

        // if the last one is not time 0, then kick it out, and then allocate :D
        if (this->timeSinceAccessed.at(allocatedAssets.back()) > 0)
        {
            std::cout << "Evicting unused memory: " << this->assetInPackageLocations[allocatedAssets.back()].assetDisplayName << std::endl;
            RemoveAssetFromMemory(allocatedAssets.back());
            buffer = assetPool.Allocate((unsigned int)assetLocation.size);
        }
        else // if it is 0, then it's needed, so it's all over
        {
            std::cerr << "Memory limit has been reached and there's nothing to evict! Printing list of loaded resources:" << std::endl;
            this->DumpResources();

            throw std::runtime_error("The allocator is full and there's nothing to evict!");
        }
    }
    int err = 0;
    zip_t *za = zip_open(assetLocation.packagePath.c_str(), ZIP_RDONLY, &err);
    if (!za)
    {
        assetPool.Free(buffer);
        return nullptr;
    }

    zip_file_t *zf = zip_fopen_index(za, assetLocation.indexInPackage, 0);
    if (!zf)
    {
        zip_close(za);
        assetPool.Free(buffer);
        return nullptr;
    }

    zip_int64_t bytesRead = zip_fread(zf, buffer, assetLocation.size);
    zip_fclose(zf);
    zip_close(za);

    if (bytesRead != (zip_int64_t)assetLocation.size)
    {
        std::cerr << "Failed to read " << assetLocation.assetDisplayName << '\n';
        assetPool.Free(buffer);
        return nullptr;
    }
    return buffer;
}

void ResourceManager::RemoveAssetFromMemory(GEGUID guid)
{
    AssetType type = this->assetInPackageLocations.at(guid).assetType;

    switch (type)
    {
    case AssetType::MESH:
        this->assetPool.Free(this->meshLibrary.at(guid));
        this->meshLibrary.erase(this->meshLibrary.find(guid));
        break;
    case AssetType::TEXTURE:
        this->assetPool.Free(this->textureLibrary.at(guid));
        this->textureLibrary.erase(this->textureLibrary.find(guid));
        break;
    case AssetType::AUDIO:
    default:
        throw std::runtime_error("Don't know how to remove this type");
    }

    this->assetInPackageLocations.erase(this->assetInPackageLocations.find(guid));
    this->timeSinceAccessed.erase(this->timeSinceAccessed.find(guid));
}

void ResourceManager::DumpResources()
{
    for (auto keyvalue : this->assetInPackageLocations)
    {
        std::string type = "Unknown";
        if (keyvalue.second.assetType == AssetType::TEXTURE)
            type = "Texture";
        else if (keyvalue.second.assetType == AssetType::MESH)
            type = "Mesh";
        else if (keyvalue.second.assetType == AssetType::AUDIO)
            type = "Audio";

        std::cout << "  " << keyvalue.second.guid << "  " << type << "  " << keyvalue.second.assetDisplayName
                  << "  (" << keyvalue.second.size << " bytes, index " << keyvalue.second.indexInPackage << ")\n";
    }

    std::cout << std::endl;
}

void ResourceManager::AgeResources()
{
    for (auto keyvalue : this->timeSinceAccessed)
    {
        keyvalue.second++;
    }
}

std::string ResourceManager::GetAssetDisplayName(GEGUID guid)
{
    auto assetIterator = this->assetInPackageLocations.find(guid);
    if (assetIterator != this->assetInPackageLocations.end())
    {
        return this->assetInPackageLocations.at(guid).assetDisplayName;
    }
    else
    {
        throw std::runtime_error("Invalid GUID");
    }
}
