#pragma once
#include <Vector2.h>
#include <string>


class Entity
{
public:
	void Initialize(const std::string& textureFilePath);
	void Update();
	void Render();
	Vector2 GetPosition();
private:
	size_t mTextureId;
	Vector2 mPosition;
};