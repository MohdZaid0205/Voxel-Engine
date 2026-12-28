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

Engine::String Engine::Application::get_title() { return _application_title; }
Engine::u32 Engine::Application::get_x() { return _application_x; }
Engine::u32 Engine::Application::get_y() { return _application_y; }
Engine::u32 Engine::Application::get_w() { return _application_w; }
Engine::u32 Engine::Application::get_h() { return _application_h; }

int main() {
	return 0;
}