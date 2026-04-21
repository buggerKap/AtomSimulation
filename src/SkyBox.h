#pragma once
#include <vector>
#include <GL\glew.h>
#include "stb_image.h"
#include "Shader.h"
#include <iostream>
#include "Camera.h"

class Skybox
{
public:
	Skybox() {};
	~Skybox();

	void init(std::vector<std::string> faces);
	void draw(Camera* camera);
	void bind(unsigned int unit);
	unsigned int GetId() { return textureID; };
	unsigned int textureID{};
	unsigned int skyboxVAO{};
	unsigned int skyboxVBO{};

private:
	Shader shader;

};