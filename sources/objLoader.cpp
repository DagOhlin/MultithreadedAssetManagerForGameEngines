#include "objLoader.hpp"

#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

void ObjLoader::LoadMesh(std::filesystem::path path, MeshData &returnMesh)
{
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Could not open OBJ file: " + path.string());

    returnMesh.vertices.clear();
    returnMesh.indices.clear();

    std::string line;
    size_t lineNumber = 0;

    while (std::getline(file, line))
    {
        ++lineNumber;

        std::istringstream iss(line);
        std::string tag;
        iss >> tag;

        if (tag == "v")
        {
            Vertex v{}; // init normal & uv
            if (!(iss >> v.pos[0] >> v.pos[1] >> v.pos[2]))
                throw std::runtime_error("Bad vertex at line " + std::to_string(lineNumber));

            returnMesh.vertices.push_back(v);
        }
        else if (tag == "f")
        {
            std::vector<uint32_t> face;
            std::string token;

            while (iss >> token)
            {
                // only pos index: "12", "12//7" & "12/5/7" == "12"
                const size_t slash = token.find('/');
                const std::string posPart = (slash == std::string::npos) ? token : token.substr(0, slash);

                int raw = 0;
                try
                {
                    raw = std::stoi(posPart);
                }
                catch (const std::exception &)
                {
                    throw std::runtime_error("Bad face index at line " + std::to_string(lineNumber));
                }

                // negativs count back from last vertex
                const int64_t count = static_cast<int64_t>(returnMesh.vertices.size());
                int64_t index = 0;
                if (raw > 0)
                    index = raw - 1;
                else if (raw < 0)
                    index = count + raw;
                else
                    throw std::runtime_error("Face index 0 is invalid at line " + std::to_string(lineNumber));

                if (index < 0 || index >= count)
                    throw std::runtime_error("Face index out of range at line " + std::to_string(lineNumber));

                face.push_back(static_cast<uint32_t>(index));
            }

            if (face.size() < 3)
                throw std::runtime_error("Face with fewer than 3 vertices at line " + std::to_string(lineNumber));

            // trigulation: (0,1,2), (0,2,3), (0,3,4) & soo on
            for (size_t i = 1; i + 1 < face.size(); ++i)
            {
                returnMesh.indices.push_back(face[0]);
                returnMesh.indices.push_back(face[i]);
                returnMesh.indices.push_back(face[i + 1]);
            }
        }
        // everything else i skip :)
    }
}