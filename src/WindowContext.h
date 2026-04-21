#pragma once
#include<SDL/SDL.h>
#include<gl/glew.h>
#include<iostream>
#include "Window.h"

class WindowContext
{
public:
};

class glewContext : public WindowContext {
public:
	glewContext() = default;
	glewContext(SDL_Window* window);
	void SwapBuffers(SDL_Window* window);
private:
	SDL_GLContext windowContext = nullptr;

};

class glfwContext : public WindowContext {
public:
	glfwContext() = default;
	glfwContext(GLFWwindow* window);
	void SwapBuffers(GLFWwindow* window);

};

