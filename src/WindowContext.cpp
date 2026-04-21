#include "WindowContext.h"

glewContext::glewContext(SDL_Window* window)
{
	windowContext = SDL_GL_CreateContext(window);
	if (!windowContext) {
		throw std::runtime_error("Failed to create OpenGL context: " + std::string(SDL_GetError()));
	}

	GLenum glewError = glewInit();
	if (glewError != GLEW_OK) {
		throw std::runtime_error("Failed to initialize GLEW: " + std::string(reinterpret_cast<const char*>(glewGetErrorString(glewError))));
	}
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
}

void glewContext::SwapBuffers(SDL_Window* window)
{
	SDL_GL_SwapWindow(window);
}

glfwContext::glfwContext(GLFWwindow* window)
{
	glfwMakeContextCurrent(window);
	
}
void glfwContext::SwapBuffers(GLFWwindow* window) {
	glfwSwapBuffers(window);
}