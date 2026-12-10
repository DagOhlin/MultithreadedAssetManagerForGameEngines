#include "gltfLoader.hpp"

#include <fastgltf/core.hpp>
#include <fastgltf/types.hpp>
#include <fastgltf/tools.hpp>

void GLTFLoader::LoadMesh(std::filesystem::path path, Mesh &returnMesh)
{
    fastgltf::Parser parser;

    // Loads from path, can also load from bytes
    auto gltfFile = fastgltf::GltfDataBuffer::FromPath(path);
    if (gltfFile.error() != fastgltf::Error::None)
    {
        throw std::runtime_error("Failed to load gltf file");
    }

    constexpr auto gltfOptions = fastgltf::Options::DontRequireValidAssetMember | fastgltf::Options::AllowDouble |
                                 fastgltf::Options::LoadExternalBuffers | fastgltf::Options::LoadExternalImages |
                                 fastgltf::Options::GenerateMeshIndices;

    auto data = parser.loadGltf(gltfFile.get(), path.parent_path(), gltfOptions);
    if (data.error() != fastgltf::Error::None)
    {
        throw std::runtime_error("Failed to load gltf file");
    }

    auto &asset = data.get();
    auto &gltfMesh = asset.meshes[0];

    std::vector<Vertex> vertices;
    uint32_t vertexOffset = 0;
    std::vector<uint32_t> indices;
    uint32_t indexOffset = 0;

    for (auto it = gltfMesh.primitives.begin(); it != gltfMesh.primitives.end(); ++it)
    {
        uint32_t vertexOffsetDelta = 0;
        { // Positions
            auto positionIt = it->findAttribute("POSITION");
            assert(positionIt != it->attributes.end()); // A mesh primitive is required to hold the POSITION attribute.
            assert(it->indicesAccessor.has_value());    // We specify GenerateMeshIndices, so we should always have indices

            auto &positionAccessor = asset.accessors[positionIt->accessorIndex];
            if (!positionAccessor.bufferViewIndex.has_value())
                continue;

            vertices.reserve(vertices.size() + positionAccessor.count);
            fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec3>(asset, positionAccessor,
                                                                      [&](fastgltf::math::fvec3 pos, std::size_t index)
                                                                      {
                                                                          vertices.push_back(Vertex{});

                                                                          vertices[vertexOffset + index].pos[0] = pos.x();
                                                                          vertices[vertexOffset + index].pos[1] = pos.y();
                                                                          vertices[vertexOffset + index].pos[2] = pos.z();

                                                                          vertices[vertexOffset + index].uv[0] = 0;
                                                                          vertices[vertexOffset + index].uv[1] = 0;
                                                                      });
            vertexOffsetDelta = static_cast<uint32_t>(positionAccessor.count);
        }
        { // Normals
            auto *normalIt = (*it).findAttribute("NORMAL");
            assert(normalIt != (*it).attributes.end());

            auto &normalAccessor = asset.accessors[normalIt->accessorIndex];
            if (!normalAccessor.bufferViewIndex.has_value())
                continue;

            if (normalAccessor.count > vertexOffsetDelta)
                throw std::runtime_error("More normals than vertices?");

            fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec3>(asset, normalAccessor,
                                                                      [&](fastgltf::math::fvec3 normal, std::size_t index)
                                                                      {
                                                                          vertices[vertexOffset + index].normal[0] = normal.x();
                                                                          vertices[vertexOffset + index].normal[1] = normal.y();
                                                                          vertices[vertexOffset + index].normal[2] = normal.z();
                                                                      });
        }
        { // UVs
            size_t baseColorTextureCoordIndex = 0;
            auto texcoordAttribute = std::string("TEXCOORD_") + std::to_string(baseColorTextureCoordIndex);
            if (const auto texcoord = it->findAttribute(texcoordAttribute); texcoord != it->attributes.end())
            {
                // Tex coord
                auto &texCoordAccessor = asset.accessors[texcoord->accessorIndex];
                if (!texCoordAccessor.bufferViewIndex.has_value())
                    continue;

                if (texCoordAccessor.count > vertexOffsetDelta)
                    throw std::runtime_error("More uvs than vertices?");

                fastgltf::iterateAccessorWithIndex<fastgltf::math::fvec2>(asset, texCoordAccessor,
                                                                          [&](fastgltf::math::fvec2 uv, std::size_t index)
                                                                          {
                                                                              vertices[vertexOffset + index].uv[0] = uv.x();
                                                                              vertices[vertexOffset + index].uv[1] = 1 - uv.y();
                                                                          });
            }
        }

        vertexOffset += vertexOffsetDelta; // bump the offset

        { // Indices
            auto &indexAccessor = asset.accessors[it->indicesAccessor.value()];
            if (!indexAccessor.bufferViewIndex.has_value())
                throw std::runtime_error("Failed to load indices");

            indices.reserve(indices.size() + indexAccessor.count);
            indices.insert(indices.end(), indexAccessor.count, 0);
            if (indexAccessor.componentType == fastgltf::ComponentType::UnsignedByte ||
                indexAccessor.componentType == fastgltf::ComponentType::UnsignedShort)
            {
                std::vector<uint16_t> temp(indexAccessor.count);
                fastgltf::copyFromAccessor<std::uint16_t>(asset, indexAccessor, temp.data());
                for (size_t index = 0; index < temp.size(); index++)
                {
                    indices[indexOffset + index] = temp[index];
                }
            }
            else
            {
                fastgltf::copyFromAccessor<std::uint32_t>(asset, indexAccessor, indices.data() + indexOffset);
            }
            indexOffset += static_cast<uint32_t>(indexAccessor.count);
        }
    }

    // return
    returnMesh.vertices.reserve(vertices.size());
    returnMesh.vertices.insert(returnMesh.vertices.end(), vertices.size(), {});
    memmove(returnMesh.vertices.data(), vertices.data(), vertices.size());

    returnMesh.indices.reserve(indices.size());
    returnMesh.indices.insert(returnMesh.indices.end(), indices.size(), 0);
    memmove(returnMesh.indices.data(), indices.data(), indices.size());
}