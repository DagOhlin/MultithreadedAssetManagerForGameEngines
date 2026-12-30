#include "chunkCulling.hpp"
#include <random>

using namespace DirectX;

ChunkCulling::ChunkCulling()
{
}

ChunkCulling::~ChunkCulling()
{
}

void ChunkCulling::Initialize(ID3D11Device *device,
                              const std::vector<GEGUID> &meshes,
                              const std::vector<GEGUID> &textures,
                              unsigned int gridWidth, unsigned int gridDepth,
                              float chunkSize, unsigned int objectsPerChunk)
{
    this->gridWidth = gridWidth;
    this->gridDepth = gridDepth;
    this->chunkSize = chunkSize;

    this->objectPool.Initialize(sizeof(GameObject), gridWidth * gridDepth * objectsPerChunk);
    this->chunks.resize(gridWidth * gridDepth);

    std::mt19937 rng(1234);
    std::uniform_real_distribution<float> offset(0.0f, chunkSize);
    std::uniform_int_distribution<size_t> pickMesh(0, meshes.size() - 1);
    std::uniform_int_distribution<size_t> pickTexture(0, textures.size() - 1);

    const float chunkHeight = 10.0f;

    for (unsigned int z = 0; z < gridDepth; z++)
    {
        for (unsigned int x = 0; x < gridWidth; x++)
        {
            Chunk &chunk = this->chunks[z * gridWidth + x];

            float minX = x * chunkSize;
            float minZ = z * chunkSize;

            chunk.bounds = BoundingBox(XMFLOAT3(minX + chunkSize / 2, 0.0f, minZ + chunkSize / 2),
                                       XMFLOAT3(chunkSize / 2, chunkHeight, chunkSize / 2));

            for (unsigned int i = 0; i < objectsPerChunk; i++)
            {
                void *memory = this->objectPool.Allocate(sizeof(GameObject));
                if (!memory)
                    throw std::runtime_error("Object pool is full");

                GameObject *object = new (memory) GameObject;

                object->mesh = meshes[pickMesh(rng)];
                object->texture = textures[pickTexture(rng)];

                object->transform.position = Vector3(minX + offset(rng), 0.0f, minZ + offset(rng));
                object->transform.rotation = Vector3::Zero();
                object->transform.scale = Vector3::One();
                object->transform.InitializeBuffer(device);

                chunk.objects.push_back(object);
            }
        }
    }
}

void ChunkCulling::InitializeCircle(ID3D11Device *device,
                                    const std::vector<GEGUID> &meshes,
                                    const std::vector<GEGUID> &textures,
                                    Vector3 center, float radius)
{
    this->objectPool.Initialize(sizeof(GameObject), textures.size());
    this->chunks.resize(textures.size());

    std::mt19937 rng(1234);
    std::uniform_int_distribution<size_t> pickMesh(0, meshes.size() - 1);

    for (size_t i = 0; i < textures.size(); i++)
    {
        float angle = XM_2PI * i / textures.size();

        GameObject *object = new (this->objectPool.Allocate(sizeof(GameObject))) GameObject;
        object->mesh = meshes[pickMesh(rng)];
        object->texture = textures[i];
        object->transform.position = Vector3(center.x + std::sin(angle) * radius,
                                             center.y,
                                             center.z + std::cos(angle) * radius);
        object->transform.InitializeBuffer(device);

        Vector3 pos = object->transform.position;
        this->chunks[i].bounds = BoundingBox(XMFLOAT3(pos.x, pos.y, pos.z), XMFLOAT3(2, 2, 2));
        this->chunks[i].objects.push_back(object);
    }
}

void ChunkCulling::ShutDown()
{
    for (Chunk &chunk : this->chunks)
    {
        for (GameObject *object : chunk.objects)
            object->~GameObject();
    }

    this->chunks.clear();
    this->objectPool.Clear();
}

std::vector<GameObject *> ChunkCulling::GetGameObjectsInView(const BoundingFrustum &frustum)
{
    std::vector<GameObject *> visible;

    for (Chunk &chunk : this->chunks)
    {
        if (frustum.Intersects(chunk.bounds))
            visible.insert(visible.end(), chunk.objects.begin(), chunk.objects.end());
    }

    return visible;
}