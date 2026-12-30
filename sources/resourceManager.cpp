#include "resourceManager.hpp"

namespace fs = std::filesystem;

ResourceManager::ResourceManager()
{
}

ResourceManager::~ResourceManager()
{
}

void ResourceManager::Initialize(ID3D11Device *borrowedDevice, bool enableMutexLocks, unsigned int assetCount)
{
    this->borrowedDevice = borrowedDevice;
    this->assetPool.Initialize(128, assetCount);
    this->dataPool.Initialize((1 << 20) * 4, assetCount * 2 + 1);
    
    this->readAndLogAllPackages();
    this->useMutexLocks = enableMutexLocks;

    //Only for visualizing memory layout
    this->memoryVisualizer.InitializeMemoryLayout(ImVec2(4, 90), ImVec2(650, 150), this->dataPool.GetMemoryStartAsInt(), this->dataPool.GetMemorySize(), (1 << 20) * 4);
}

void ResourceManager::ShutDown()
{
    // Call destructors on pool allocated memory
    // Don't need to free data since pools will be cleared right after
    for (auto it = this->textureLibrary.begin(); it != this->textureLibrary.end(); ++it)
    {
        it->second->~Texture();
    }

    for (auto it = this->meshLibrary.begin(); it != this->meshLibrary.end(); ++it)
    {
        it->second->~Mesh();
    }

    for (auto it = this->musicTrackLibrary.begin(); it != this->musicTrackLibrary.end(); ++it)
    {
        it->second->~MusicTrack();
    }

    // Clear the pools releasing all memory
    this->assetPool.Clear();
    this->dataPool.Clear();
}

Texture *ResourceManager::LoadTexture(GEGUID guid)
{
    std::unique_lock<std::mutex> lock(this->managerMutex, std::defer_lock);
    if (this->useMutexLocks)
        lock.lock();

    this->timeSinceAccessed[guid] = 0;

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

    // Allocate asset
    void *memTemp = TryAllocateFromPool(this->assetPool, sizeof(Texture), "Could not allocate texture");
    Texture *texture = new (memTemp) Texture; // calls the constructor

    // Allocate data
    texture->width = h->width;
    texture->height = h->height;
    uint32_t size = h->width * h->height * 4;
    texture->textureData = TryAllocateFromPool(this->dataPool, size, "Could not allocate texture data");
    std::copy(pixels, pixels + size, static_cast<unsigned char *>(texture->textureData));

    texture->Initialize(this->borrowedDevice);

    // Free temp data
    this->dataPool.Free(rawAssetData);

    textureLibrary[guid] = texture;

    // Only for visualizing the memory layout. ONLY TEST FOR NOW
    this->memoryVisualizer.AddBlock((uint64_t)texture->textureData, (uint64_t)size, 0);

    return texture;
}

Mesh *ResourceManager::LoadMesh(GEGUID guid)
{
    std::unique_lock<std::mutex> lock(this->managerMutex, std::defer_lock);
    if (this->useMutexLocks)
        lock.lock();

    this->timeSinceAccessed[guid] = 0;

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

    auto *h = static_cast<GEMeshHeader *>(rawAssetData);
    auto *v = reinterpret_cast<Vertex *>(h + 1);
    auto *i = reinterpret_cast<uint32_t *>(v + h->vertexCount);

    // Allocate asset
    void *memTemp = TryAllocateFromPool(this->assetPool, sizeof(Mesh), "Could not allocate mesh");
    Mesh *mesh = new (memTemp) Mesh; // calls the constructor

    // Allocate data
    mesh->vertexCount = h->vertexCount;
    mesh->indexCount = h->indexCount;

    mesh->vertices = (Vertex *)TryAllocateFromPool(this->dataPool, mesh->vertexCount * sizeof(Vertex), "Could not allocate vertex data");
    std::copy(v, v + h->vertexCount, mesh->vertices);

    mesh->indices = (uint32_t *)TryAllocateFromPool(this->dataPool, mesh->indexCount * sizeof(uint32_t), "Could not allocate index data");
    std::copy(i, i + h->indexCount, mesh->indices);

    mesh->GetVertexBuffer().Initialize(this->borrowedDevice, sizeof(Vertex), mesh->vertexCount, mesh->vertices, false);
    mesh->GetIndexBuffer().Initialize(this->borrowedDevice, mesh->indexCount, mesh->indices);

    // Free temp data
    this->dataPool.Free(rawAssetData);

    meshLibrary[guid] = mesh;

    // Only for visualizing the memory layout
    this->memoryVisualizer.AddBlock((uint64_t)mesh->vertices, (uint64_t)(mesh->vertexCount * sizeof(Vertex)), 1);
    this->memoryVisualizer.AddBlock((uint64_t)mesh->indices, (uint64_t)(mesh->indexCount * sizeof(uint32_t)), 2);

    return mesh;
}

MusicTrack *ResourceManager::LoadMusicTrack(GEGUID guid)
{
    std::unique_lock<std::mutex> lock(this->managerMutex, std::defer_lock);
    if (this->useMutexLocks)
        lock.lock();

    auto trackIterator = musicTrackLibrary.find(guid);
    if (trackIterator != musicTrackLibrary.end())
        return trackIterator->second;

    auto locationIterator = assetInPackageLocations.find(guid);
    if (locationIterator == assetInPackageLocations.end())
        throw std::runtime_error("asset not found in packages");
    if (locationIterator->second.assetType != AUDIO)
        throw std::runtime_error("GUID is not audio");

    void *memTemp = TryAllocateFromPool(this->assetPool, sizeof(MusicTrack), "Could not allocate music track");
    MusicTrack *track = new (memTemp) MusicTrack; // calls the constructor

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
            MeshData mesh;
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

            TextureData texture;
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
            header.push_back({{"guid", GUIDGenerator::GetGUID(name, fileSize)},
                              {"index", 0},
                              {"name", name},
                              {"size", fileSize},
                              {"type", "Audio"},
                              {"file", folderName + "/" + name}});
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

        zip_uint64_t fileSize = fs::file_size(entry.path());
        header.push_back({{"guid", GUIDGenerator::GetGUID(name, fileSize)},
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
    std::string errorMessage = "No room in pool for " + assetLocation.assetDisplayName;
    void *buffer = TryAllocateFromPool(this->dataPool, (unsigned int)assetLocation.size, errorMessage);
    int err = 0;
    zip_t *za = zip_open(assetLocation.packagePath.c_str(), ZIP_RDONLY, &err);
    if (!za)
    {
        dataPool.Free(buffer);
        return nullptr;
    }

    zip_file_t *zf = zip_fopen_index(za, assetLocation.indexInPackage, 0);
    if (!zf)
    {
        zip_close(za);
        dataPool.Free(buffer);
        return nullptr;
    }

    zip_int64_t bytesRead = zip_fread(zf, buffer, assetLocation.size);
    zip_fclose(zf);
    zip_close(za);

    if (bytesRead != (zip_int64_t)assetLocation.size)
    {
        std::cerr << "Failed to read " << assetLocation.assetDisplayName << '\n';
        dataPool.Free(buffer);
        return nullptr;
    }
    return buffer;
}

bool ResourceManager::MakeSpaceForAssets()
{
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
        return true;
    }
    else // if it is 0, then it's needed, so it's all over
    {
        std::cerr << "Memory limit has been reached and there's nothing to evict! Printing list of loaded resources:" << std::endl;
        this->DumpResourcesToConsole();

        throw std::runtime_error("The allocator is full and there's nothing to evict!");
    }

    return false;
}

void ResourceManager::RemoveAssetFromMemory(GEGUID guid)
{
    AssetType type = this->assetInPackageLocations.at(guid).assetType;

    switch (type)
    {
    case AssetType::MESH:
    {
        uint64_t vertexStart = (uint64_t)this->meshLibrary.at(guid)->vertices;
        this->memoryVisualizer.RemoveBlock(vertexStart);

        uint64_t indexStart = (uint64_t)this->meshLibrary.at(guid)->indices;
        this->memoryVisualizer.RemoveBlock(indexStart);

        this->dataPool.Free(this->meshLibrary.at(guid)->vertices);
        this->dataPool.Free(this->meshLibrary.at(guid)->indices);

        this->meshLibrary.at(guid)->~Mesh();
        this->assetPool.Free(this->meshLibrary.at(guid));
        this->meshLibrary.erase(this->meshLibrary.find(guid));
        break;
    }
    case AssetType::TEXTURE:
    {
        uint64_t textureStart = (uint64_t)this->textureLibrary.at(guid)->textureData;
        this->memoryVisualizer.RemoveBlock(textureStart);

        this->dataPool.Free(this->textureLibrary.at(guid)->textureData);

        this->textureLibrary.at(guid)->~Texture();
        this->assetPool.Free(this->textureLibrary.at(guid));
        this->textureLibrary.erase(this->textureLibrary.find(guid));
        break;
    }
    case AssetType::AUDIO:
    {
    }
    default:
        throw std::runtime_error("Don't know how to remove this type");
    }

    // this->assetInPackageLocations.erase(this->assetInPackageLocations.find(guid));
    this->timeSinceAccessed.erase(this->timeSinceAccessed.find(guid));
}

void *ResourceManager::TryAllocateFromPool(PoolAllocator &allocator, unsigned int size, std::string errorMessage)
{
    void *returnValue = allocator.Allocate(size);
    if (!returnValue)
    {
        std::cerr << errorMessage << std::endl;

        while (!returnValue && MakeSpaceForAssets())
        {
            returnValue = allocator.Allocate(size);
        }
    }

    return returnValue;
}

void ResourceManager::DumpResourcesToConsole()
{
    for (auto keyvalue : this->assetInPackageLocations)
    {
        std::string type = "Unknown";
        if (keyvalue.second.assetType == AssetType::TEXTURE)
        {
            if (this->textureLibrary.find(keyvalue.second.guid) == this->textureLibrary.end())
                continue;

            type = "Texture";
        }
        else if (keyvalue.second.assetType == AssetType::MESH)
        {
            if (this->meshLibrary.find(keyvalue.second.guid) == this->meshLibrary.end())
                continue;

            type = "Mesh";
        }
        else if (keyvalue.second.assetType == AssetType::AUDIO)
        {
            if (this->musicTrackLibrary.find(keyvalue.second.guid) == this->musicTrackLibrary.end())
                continue;

            type = "Audio";
        }

        std::cout << "  " << keyvalue.second.guid << "  " << type << "  " << keyvalue.second.assetDisplayName
                  << "  (" << keyvalue.second.size << " bytes, index " << keyvalue.second.indexInPackage << ")\n";
    }

    std::cout << std::endl;
}

void ResourceManager::AgeResources()
{
    std::unique_lock<std::mutex> lock(this->managerMutex, std::defer_lock);
    if (this->useMutexLocks)
        lock.lock();
    for (auto &keyvalue : this->timeSinceAccessed)
    {
        keyvalue.second++;
    }
}

std::string ResourceManager::GetAssetDisplayName(GEGUID guid)
{
    std::unique_lock<std::mutex> lock(this->managerMutex, std::defer_lock);
    if (this->useMutexLocks)
        lock.lock();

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

// Only for visualizing the memory layout
void ResourceManager::BuildImGuiWidgets()
{
    this->memoryVisualizer.BuildMemoryLayoutWidget();
}

void ResourceManager::PushSample()
{
    float deltaTime = 1 / ImGui::GetIO().Framerate;
    if(this->timeReset <= 0)
    {
        this->memoryVisualizer.PushUsageSample(this->dataPool.GetAllocatedMemorySize());
        this->timeReset = 1;
    }
    this->timeReset = this->timeReset - deltaTime;
}

void ResourceManager::DrawHistogram()
{
    // Quick fix?
    static uint64_t max = this->dataPool.GetAllocatedMemorySize();
    uint64_t newSize = this->dataPool.GetAllocatedMemorySize();
    if (newSize > max)
    {
        max = newSize;
    }

    this->memoryVisualizer.DrawUsageHistogram(max);

    // old
    // this->memoryVisualizer.DrawUsageHistogram(this->dataPool.GetMemorySize());
}
