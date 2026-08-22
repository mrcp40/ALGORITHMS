#include "Entity.h"
#include "TextureManager.h"


void Entity::Initialize(const std::string& textureFilePath)
{
	mTextureId = TextureManager::Get()->LoadTexture(textureFilePath);
	float x = (rand() % 400)-200;
	float y = (rand() % 400) - 200;
	Vector2 p(x, y);
	mPosition = p;
}

void Entity::Update()
{
	float x = (rand() % 400) - 200;
	float y = (rand() % 400) - 200;
	Vector2 p(x, y);
	mPosition = p;
}

void Entity::Render()
{
	TextureManager* textureManager = TextureManager::Get();
	textureManager->GetMap()[mTextureId].Print();
}

Vector2 Entity::GetPosition()
{
	return mPosition;
}
