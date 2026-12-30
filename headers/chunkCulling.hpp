#pragma once 
#include "gameObject.hpp"
#include <vector>
#include <d3d11.h>
#include <DirectXMath.h>
#include <DirectXCollision.h>
#include "poolAllocator.hpp"


class ChunkCulling
{
private:
    struct Chunk
    {
        DirectX::BoundingBox bounds;       
        std::vector<GameObject *> objects; 
    };

    std::vector<Chunk> chunks; 
    unsigned int gridWidth = 0;
    unsigned int gridDepth = 0;
    float chunkSize = 0.0f;

    PoolAllocator objectPool;
    
public:
    ChunkCulling();
    ~ChunkCulling();

    void Initialize(ID3D11Device *device,
                    const std::vector<GEGUID> &meshes,
                    const std::vector<GEGUID> &textures,
                    unsigned int gridWidth, unsigned int gridDepth,
                    float chunkSize, unsigned int objectsPerChunk);
    
    void InitializeCircle(ID3D11Device *device,
                      const std::vector<GEGUID> &meshes,
                      const std::vector<GEGUID> &textures,
                      Vector3 center, float radius);
	
    void ShutDown();

    std::vector<GameObject *> GetGameObjectsInView(const DirectX::BoundingFrustum &frustum);


};


