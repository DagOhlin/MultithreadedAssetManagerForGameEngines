#pragma once

#include <filesystem>
#include "texture.hpp"

class TextureLoader
{
public:
    TextureLoader() = default;
    ~TextureLoader() = default;

    virtual void LoadTexture(std::filesystem::path path, TextureData &returnTexture);
};
