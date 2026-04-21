#include "Window.h"

SDLwindow::SDLwindow(float width, float height, const std::string& windowTitle) {

	SDL_Init(SDL_INIT_EVERYTHING); //initalise everything

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8); //Min no of bits used to diplay colour
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);// set up z-buffer
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1); // set up double buffer  

	window = SDL_CreateWindow(windowTitle.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_OPENGL);
	this->screenHeight = height;
	this->screenWidth = width;

	if (width <= 0 || height <= 0) { throw std::runtime_error("Window size violates class invariants"); }


	if (!window) {
		throw std::runtime_error("Failed to create SDL window: " + std::string(SDL_GetError()));
	}
}



glfwWindow::glfwWindow(float width, float height, const std::string& windowTitle)
{
	glfwInit();
	window = glfwCreateWindow(width, height, windowTitle.c_str(), NULL, NULL);
	this->screenWidth = width;
	this->screenHeight = height;

	print();

}

glfwWindow::~glfwWindow()
{
	if (!window)
	{
		glfwTerminate();// terminate the glfw function
	}
}
