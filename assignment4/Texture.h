#pragma once

#include <iostream>
#include <string>

class Texture
{
public:
	Texture()
	{ }

	Texture(const std::string& filePath)
		:mFilePath(filePath)
	{ }

	void Print()
	{
		std::cout << "Rendering<" << mFilePath << ">\n";
	}

private:
	std::string mFilePath;
};