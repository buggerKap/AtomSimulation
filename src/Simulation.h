#pragma once
#define _USE_MATH_DEFINES
#include"Display.h"
#include<SDL/SDL.h>
#include<cmath>
#include<GL\glew.h>
#include<vector>
#include<iostream>
#include<string>
#include<glm\glm.hpp>
#include"Shader.h"
#include"Transform.h"
#include"Texture.h"
#include"Camera.h"
#include"Mesh.h"
#include"Planet.h"
#include"SkyBox.h"

//the state of the program
enum GAMESTATE {
	PLAY,
	EXIT
};


class Simulation
{

public:
	Simulation();
	void init();
	GAMESTATE _programState;
private:
	void update();
	void DrawScene();
	void RenderSkyBox();
	void RenderSphere();
	void updateDeltaTime();
	float getRefreshRate();
	Display _gameDisplay;
	Camera _mainCamera;
	Mesh earthMesh;
	Mesh moonMesh;
	Skybox skybox;
	Texture moon_diffuse;
	Texture earthTexture_diffuse;
	Texture earthTexture_normal;
	Texture earthTexture_Clouds;
	Transform earthTransform;
	Transform moonTransform;
	Texture CubeTexture2;
	float counter = 0;
	float lastTime, deltaTime;
	glm::vec3 lightPos;

	Shader Shading;
	Shader Normal;

	Sphere earth;
	Sphere moon;


	Planet* Moon;

	std::vector<std::string> texture_face =
	{
		"..\\AtomSimulation\\res\\skybox\\space\\right.png",
		"..\\AtomSimulation\\res\\skybox\\space\\left.png",
		"..\\AtomSimulation\\res\\skybox\\space\\top.png",
		"..\\AtomSimulation\\res\\skybox\\space\\bottom.png",
		"..\\AtomSimulation\\res\\skybox\\space\\front.png",
		"..\\AtomSimulation\\res\\skybox\\space\\back.png"
	};

};

