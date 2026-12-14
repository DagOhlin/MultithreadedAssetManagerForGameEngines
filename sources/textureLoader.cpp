#include "textureLoader.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

void TextureLoader::LoadTexture(std::filesystem::path path, Texture &returnTexture)
{
    int width, height, n;
    unsigned char *imageData = stbi_load(path.string().c_str(), &width, &height, &n, 4);

    returnTexture.SetValues(imageData, width, height);

    stbi_image_free(imageData);
}