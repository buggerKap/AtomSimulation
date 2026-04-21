#pragma once
#include<iostream>
#include <GL/glew.h>
#include<string>
#include<fstream>
#include"stb_image.h"


class Texture
{
public:
	Texture() {};
	void Init(const std::string& textureFile);
	void Bind(unsigned int textureBit);
	~Texture();
	//getters
	unsigned int GetTextureId() { return Id; };
private:
	unsigned int Id = 0 ;
};

