#include "input.h"

#include "state.h"

void Input::Update(GLFWwindow* window)
{
}

void Keyboard_Callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void CursorPos_Callback(GLFWwindow* window, double xpos, double ypos)
{
}

void Scroll_Callback(GLFWwindow* window, double xoffset, double yoffset)
{
}

void Click_Callback(GLFWwindow* window, int button, int action, int mods)
{
}
