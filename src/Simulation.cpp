#include "Simulation.h"
#include <glm/glm.hpp>
#include<fstream>

 
Simulation::Simulation() :_gameDisplay(1440, 720, "game Window")
{
	_programState = GAMESTATE::PLAY;
}

//get the delta time
float Simulation::getRefreshRate()
{
	SDL_DisplayMode mode;
	if (SDL_GetCurrentDisplayMode(0, &mode) == 0 && mode.refresh_rate > 0) {
		float rate = static_cast<float>(mode.refresh_rate);
		std::cout << "[DEBUG] Detected Refresh Rate: " << rate << "hz \n";
		return rate;
	}
	std::cout << "[DEBUG] no Detected Refresh rate \n";
	return 60.0f;
}

void Simulation::init() {
	_mainCamera.initCamera(glm::vec3(0, 0, -25), float(70), (float)_gameDisplay.getWidth() / (float)_gameDisplay.getHeight(), 0.1f, 1000.0f);

	Shading.Init("..\\AtomSimulation\\res\\shader.vert","..\\AtomSimulation\\res\\shader.frag"); //initialize shading shader
	Normal.Init("..\\AtomSimulation\\res\\ADS.vert", "..\\AtomSimulation\\res\\ADS.frag");

	earthTexture_diffuse.Init("..\\AtomSimulation\\res\\planet_texture\\earth_map_diffuse.jpg");
	moon_diffuse.Init("..\\AtomSimulation\\res\\planet_texture\\moon_diffuse.jpg");

	earthTexture_Clouds.Init("..\\AtomSimulation\\res\\planet_texture\\earth_clouds.jpg");
	earthTexture_normal.Init("..\\AtomSimulation\\res\\planet_texture\\earth_normal_map.png");

	moon.Set(5, 16, 8);
	moon.Load();
	glm::vec3 pos =glm::vec3(10, 1, 10);
	glm::vec3 rot =glm::vec3(-90, 0, -15);
	glm::vec3 scale = glm::vec3(1);
	earthTransform.init(pos, rot, scale);


	pos = glm::vec3(-10, 1, 2);


	moonTransform.init(pos, rot, scale);
	skybox.init(texture_face);

	earth.Set(5,1080, 540);
	earth.Load();

	earthMesh.initModel(earth.getModel());
	moonMesh.initModel(moon.getModel());

	update();//start updating 
}

void Simulation::update() {
	while (_programState != GAMESTATE::EXIT) {
		DrawScene();// draw screen
		updateDeltaTime();
		earthTransform.setRot(earthTransform.getRot() + glm::vec3(0,0,-1) * deltaTime);
		moonTransform.setRot(earthTransform.getRot() + glm::vec3(0,0,0.1) * deltaTime);
	}
}

void Simulation::updateDeltaTime() {
	float currentTime = SDL_GetTicks() / 1000.0f;
	deltaTime = currentTime - lastTime;
	lastTime = currentTime;
}

void Simulation::DrawScene() {
	_gameDisplay.ClearDisplay(0.0f, 0.0f, 1.0f, 1.0f);//swap the screen buffers

	RenderSkyBox();
	RenderSphere();

	_gameDisplay.SwapBuffer();

}



void Simulation::RenderSkyBox() {
	skybox.draw(&_mainCamera);
}

//light directional variable for the normal shader
void Simulation::RenderSphere() {

	//normal map shader

	lightPos.x = 1 + (sin(deltaTime)) * 10.0f;
	lightPos.z = (sin(deltaTime) / deltaTime) + 2.0f;
	
	Normal.Bind();

	Normal.setMat4("view", _mainCamera.getView());
	Normal.setMat4("projection", _mainCamera.getProjection());
	Normal.setMat4("model", earthTransform.getModel());

	Normal.setFloat("time", counter);

	Normal.setVec3("lightColor", glm::vec3(0.6,0.6,0.63));
	Normal.setVec3("viewPos", _mainCamera.getPos());
	Normal.setVec3("lightPos", glm::vec3(1));
	earthTexture_diffuse.Bind(0);
	Normal.setInt("textureDiffuse", 0);

	


	earthMesh.draw();

	Shading.Bind();

	Shading.setMat4("view", _mainCamera.getView());
	Shading.setMat4("projection", _mainCamera.getProjection());
	Shading.setMat4("model", moonTransform.getModel());
	Shading.setFloat("time", counter);
	moon_diffuse.Bind(0);
	Shading.setInt("planet_DiffuseTexture", 0);




	moonMesh.draw();
}
