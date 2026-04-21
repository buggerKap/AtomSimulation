#include "Display.h"

#if DISPLAY_MODE 

Display::Display(float width, float height, const std::string& Title) :_window(width, height, Title.c_str()),
_context(_window.GetWindow())
{
	this->screenWidth = width;
	this->screenHeight = height;
	std::cout << "window created " << Title.c_str() <<std::endl;
}

void Display::SwapBuffer() {
	_context.SwapBuffers(_window.GetWindow());
}

void Display::ClearDisplay(float r, float g, float b, float a)
{
	glClearColor(r, g, b, a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clear colour and depth buffer - set colour to colour defined in glClearColor
}
#else

#endif // Debug
