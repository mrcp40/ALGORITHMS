#include "TextureManager.h"
#include <Global.h>

TextureManager* TextureManager::Get()
{
	static TextureManager iInstance;
	return &iInstance;
}

size_t TextureManager::LoadTexture(const std::string& filePath)
{
	std::size_t key=Global::HashFunction(filePath);
	if (!mTextures.Has(key))
	{
		Texture t{ filePath };
		mTextures.Insert(key, t);
	}
	return key;
}

UnorderedMap<std::size_t, Texture>& TextureManager::GetMap()
{
	return mTextures;
}
