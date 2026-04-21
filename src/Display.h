#pragma once
#include "Window.h"
#include "WindowContext.h"
#include <SDL/SDL.h>

//Wrapper class for  the Window and window context 
//supports SDL and GLFW
#define DISPLAY_MODE true

class Display
{
public:
	Display() = default;
	Display(float width,float height, const std::string& Title);
	
	void SwapBuffer();
	void ClearDisplay(float r, float g, float b, float a);
	int getHeight() {
		return screenHeight;
	}

	int getWidth() {
		return screenWidth;
	}


private:
	SDLwindow _window;
	glewContext  _context;
	glfwContext  _glfwContext;
	glfwWindow _glfwWindow;
	int screenHeight{ 0 };
	int screenWidth{ 0 };
};

