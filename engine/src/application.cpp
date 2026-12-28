#include "application.hpp"

Engine::Application::Application(String title, u32 x, u32 y, u32 w, u32 h) {
	_application_title = title;
	_application_x = x;
	_application_y = y;
	_application_w = w;
	_application_h = h;
	
	// FIXME: make sure that before calling this glfw has been initilized properly
	_application_pointer = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);
}

Engine::Application::Application(String title, u32 w, u32 h) {
	_application_title = title;
	_application_x = 0;
	_application_y = 0;
	_application_w = w;
	_application_h = h;

	// FIXME: make sure that before calling this glfw has been initilized properly
	_application_pointer = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);

}

int main() {
	return 0;
}