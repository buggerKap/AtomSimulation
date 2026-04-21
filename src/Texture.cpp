#include "Texture.h"

void Texture::Init(const std::string& textureFile)
{
	//declare local variables
	int height;
	int width;
	int nrChannels;

	//generate textures 
	glGenTextures(1, &Id);
	glBindTexture(GL_TEXTURE_2D, Id);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	unsigned char* imageData = 0;
	imageData = stbi_load(textureFile.c_str(), &width, &height, &nrChannels, 4);
	if (imageData) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageData);
	}

	else {
		std::cerr << "No file found: " << textureFile << " " << std::endl;
	}
	stbi_image_free(imageData);
}

void Texture::Bind(unsigned int textureBit)
{
	glActiveTexture(GL_TEXTURE0 + textureBit);
	glBindTexture(GL_TEXTURE_2D, Id);
}

Texture::~Texture() {
	glDeleteTextures(1, &Id);
}