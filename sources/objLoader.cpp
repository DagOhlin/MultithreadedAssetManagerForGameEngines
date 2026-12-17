#include "objLoader.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct CornerKey
{
    int64_t p, t, n; // -1 = not present
    bool operator==(const CornerKey& o) const { return p == o.p && t == o.t && n == o.n; }
};

struct CornerKeyHash
{
    size_t operator()(const CornerKey& k) const
    {
        size_t h = std::hash<int64_t>{}(k.p);
        h ^= std::hash<int64_t>{}(k.t) + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
        h ^= std::hash<int64_t>{}(k.n) + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
        return h;
    }
};

// Converts a 1-based / negative OBJ index to a 0-based one. Returns -1 if the part is missing.
int64_t Resolve(const std::string& s, size_t count, size_t line)
{
    if (s.empty())
        return -1;

    int raw = 0;
    try { raw = std::stoi(s); }
    catch (const std::exception&) { throw std::runtime_error("Bad index at line " + std::to_string(line)); }

    int64_t idx = (raw > 0) ? raw - 1 : (raw < 0 ? static_cast<int64_t>(count) + raw : -2);
    if (idx < 0 || idx >= static_cast<int64_t>(count))
        throw std::runtime_error("Index out of range at line " + std::to_string(line));
    return idx;
}

} // namespace

void ObjLoader::LoadMesh(std::filesystem::path path, MeshData& returnMesh)
{
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Could not open OBJ file: " + path.string());

    returnMesh.vertices.clear();
    returnMesh.indices.clear();

    std::vector<std::array<float, 3>> positions;
    std::vector<std::array<float, 2>> uvs;
    std::vector<std::array<float, 3>> normals;
    std::unordered_map<CornerKey, uint32_t, CornerKeyHash> unique;

    std::string line;
    size_t lineNumber = 0;

    while (std::getline(file, line))
    {
        ++lineNumber;
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag == "v")
        {
            std::array<float, 3> p{};
            if (!(ss >> p[0] >> p[1] >> p[2]))
                throw std::runtime_error("Bad vertex at line " + std::to_string(lineNumber));
            positions.push_back(p);
        }
        else if (tag == "vt")
        {
            std::array<float, 2> t{};
            if (!(ss >> t[0] >> t[1]))
                throw std::runtime_error("Bad UV at line " + std::to_string(lineNumber));
            t[1] = 1.0f - t[1]; // OBJ origin is bottom-left; remove this line if your renderer expects that
            uvs.push_back(t);
        }
        else if (tag == "vn")
        {
            std::array<float, 3> n{};
            if (!(ss >> n[0] >> n[1] >> n[2]))
                throw std::runtime_error("Bad normal at line " + std::to_string(lineNumber));
            normals.push_back(n);
        }
        else if (tag == "f")
        {
            std::vector<uint32_t> face;
            std::string token;

            while (ss >> token)
            {
                // Split "p/t/n" into up to three strings (empty if missing)
                std::string part[3];
                size_t which = 0;
                for (char c : token)
                {
                    if (c == '/') { if (++which > 2) break; }
                    else part[which] += c;
                }

                CornerKey key{ Resolve(part[0], positions.size(), lineNumber),
                               Resolve(part[1], uvs.size(), lineNumber),
                               Resolve(part[2], normals.size(), lineNumber) };
                if (key.p < 0)
                    throw std::runtime_error("Face without position at line " + std::to_string(lineNumber));

                auto it = unique.find(key);
                if (it == unique.end())
                {
                    Vertex v{};
                    for (int i = 0; i < 3; ++i) v.pos[i] = positions[key.p][i];
                    if (key.t >= 0) for (int i = 0; i < 2; ++i) v.uv[i] = uvs[key.t][i];
                    if (key.n >= 0) for (int i = 0; i < 3; ++i) v.normal[i] = normals[key.n][i];

                    const uint32_t newIndex = static_cast<uint32_t>(returnMesh.vertices.size());
                    returnMesh.vertices.push_back(v);
                    it = unique.emplace(key, newIndex).first;
                }
                face.push_back(it->second);
            }

            if (face.size() < 3)
                throw std::runtime_error("Face with fewer than 3 vertices at line " + std::to_string(lineNumber));

            for (size_t i = 1; i + 1 < face.size(); ++i)
            {
                returnMesh.indices.push_back(face[0]);
                returnMesh.indices.push_back(face[i]);
                returnMesh.indices.push_back(face[i + 1]);
            }
        }
    }
}