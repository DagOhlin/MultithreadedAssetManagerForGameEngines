#include "evictionTest.hpp"
#include "common.hpp"

void EvictionTest::Initialize(ID3D11Device *borrowedDevice)
{
    this->myResources.Initialize(borrowedDevice, false, 5);
}

bool EvictionTest::UpdateTest(unsigned int frame)
{
    if (frame == 0)
    {
        std::cout << "================ Resource eviction test begin ================" << std::endl;
    }

    if (this->testIterator == 0)
    {
        return Test1(frame);
    }
    else if (this->testIterator == 1)
    {
        return Test2(frame);
    }

    return false;
}

bool EvictionTest::Test1(unsigned int frame)
{
    try
    {
        if (frame % 2 == 0)
        {
            if (this->meshIterator >= this->meshes.size())
            {
                std::cerr << "Too few assets" << std::endl;
                throw std::runtime_error("Failed test");
            }

            GEGUID guid = this->meshes.at(this->meshIterator);
            this->myResources.LoadMesh(guid);
            this->meshIterator++;
            this->loadedMeshes.push_back(guid);
        }
        else
        {
            if (this->texIterator >= this->textures.size())
            {
                std::cerr << "Too few assets" << std::endl;
                throw std::runtime_error("Failed test");
            }

            GEGUID guid = this->textures.at(this->texIterator);
            this->myResources.LoadTexture(guid);
            this->texIterator++;
            this->loadedTextures.push_back(guid);
        }

        for (auto guid : this->loadedMeshes)
        {
            this->myResources.LoadMesh(guid);
        }

        for (auto guid : this->loadedTextures)
        {
            this->myResources.LoadTexture(guid);
        }
    }
    catch (const std::exception &e)
    {
        std::string error = e.what();
        if (error == "Failed test")
            throw std::runtime_error("Failed test");

        std::cout << "Error message: " << e.what() << '\n';

        if (frame == 5)
        {
            std::cout << "test succeeded" << std::endl;
            return true;
        }
        else
        {
            throw std::runtime_error("Failed test");
        }
    }

    return false;
}

bool EvictionTest::Test2(unsigned int frame)
{
    return false;
}
