#pragma once

#include "Texture.h"
#include <UnorderedMap.h>


class TextureManager
{
public:
	static TextureManager* Get();
	size_t LoadTexture(const std::string& filePath);
	UnorderedMap<std::size_t, Texture>& GetMap();
private:
	UnorderedMap<std::size_t, Texture> mTextures;
};