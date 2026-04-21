#pragma once
#include<iostream>
#include<gl\glew.h>
#include<SDL\SDL.h>
#include<glfw\glfw3.h>

class Window
{
public:
	virtual ~Window() {};
	virtual void print() = 0;
	int getScreenHeight() { return screenHeight; };
	int getScreenWidth() { return screenWidth; };


private:
protected:
	int screenHeight{ 0 };
	int screenWidth{ 0 };
};

class SDLwindow : public Window {
public:
	SDLwindow() = default;
	SDLwindow(float width, float height, const std::string& windowTitle);

	virtual void print() {
		std::cout << "i am glewWindow";
	}
	SDL_Window* GetWindow() { return window; };


private:
	SDL_Window* window;
};


class glfwWindow : public Window {
public:
	glfwWindow() = default;
	glfwWindow(float width, float height, const std::string& windowTitle);

	virtual void print() {
		std::cout << "i am glfwWindow";
	}
	GLFWwindow* getWindow() { return window; };
	~glfwWindow();
private:
	GLFWwindow* window;

};

