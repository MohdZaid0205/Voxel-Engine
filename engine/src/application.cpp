#include "application.hpp"

#pragma region Engine::Application Implementation

Engine::Application::Application(String title, u32 x, u32 y, u32 w, u32 h) {
	_application_title = title;
	_application_x = x;
	_application_y = y;
	_application_w = w;
	_application_h = h;

	// FIXME: make sure that before calling this glfw has been initilized properly
	auto init_wind = Engine::Attempt::to(Engine::Startup::initWind, &_application_pointer)
		.does("Engine::Startup::initWind(&_application_pointer)"_D)
		.pass("Engine::Startup::initWind(&_application_pointer)"_D)
		.fail("Engine::Startup::initWind(&_application_pointer)"_D)
		.execute();
	glfwSetWindowTitle(_application_pointer, title.c_str());
	glfwSetWindowSize(_application_pointer, w, h);
	glfwSetWindowPos(_application_pointer, x, y);
}

Engine::Application::Application(String title, u32 w, u32 h) {
	_application_title = title;
	_application_w = w;
	_application_h = h;

	int x = 0;
	int y = 0;

	// FIXME: make sure that before calling this glfw has been initilized properly
	auto init_wind = Engine::Attempt::to(Engine::Startup::initWind, &_application_pointer)
		.does("Engine::Startup::initWind(&_application_pointer)"_D)
		.pass("Engine::Startup::initWind(&_application_pointer)"_D)
		.fail("Engine::Startup::initWind(&_application_pointer)"_D)
		.execute();
	glfwSetWindowTitle(_application_pointer, title.c_str());
	glfwSetWindowSize(_application_pointer, w, h);
	glfwGetWindowPos(_application_pointer, &x, &y);
	
	if (x >= 0) _application_x = x;
	if (y >= 0) _application_y = y;
}

Engine::Application::~Application() = default;

#pragma endregion

#pragma region Application Getters & Setters

Engine::String Engine::Application::get_title() { return _application_title; }
Engine::u32 Engine::Application::get_x() { return _application_x; }
Engine::u32 Engine::Application::get_y() { return _application_y; }
Engine::u32 Engine::Application::get_w() { return _application_w; }
Engine::u32 Engine::Application::get_h() { return _application_h; }
GLFWwindow* Engine::Application::get_window() { return _application_pointer; }

void Engine::Application::set_title(String title) { _application_title = title; }
void Engine::Application::set_x(u32 x) { _application_x = x; }
void Engine::Application::set_y(u32 y) { _application_y = y; }
void Engine::Application::set_w(u32 w) { _application_w = w; }
void Engine::Application::set_h(u32 h) { _application_h = h; }

#pragma endregion

#pragma region Application Exceptions and Warnings
Engine::Attempt::Status Engine::ApplicationCreationException(String message){
	return Engine::Attempt::makeError("ApplicationCreationException", message);
}
Engine::Attempt::Status Engine::ApplicationUpdationException(String message){
	return Engine::Attempt::makeError("ApplicationUpdationException", message);
}
#pragma endregion

int main() {
	SetConsoleOutputCP(CP_UTF8);
	auto init_glfw = Engine::Attempt::to(Engine::Startup::initGlfw)
		.does("Engine::Startup::initGlfw"_D)
		.pass("Engine::Startup::initGlfw"_D)
		.fail("Engine::Startup::initGlfw"_D)
		.execute();
	auto build_app = Engine::Attempt::to(Engine::create_application)
		.does("Engine::create_application()"_D)
		.pass("Engine::create_application()"_D)
		.fail("Engine::create_application()"_D)
		.execute();
	auto init_glad = Engine::Attempt::to(Engine::Startup::initGlad)
		.does("Engine::Startup::initGlad"_D)
		.pass("Engine::Startup::initGlad"_D)
		.fail("Engine::Startup::initGlad"_D)
		.execute();

	if (build_app.has_value()) {
		auto application = build_app.value();
		while (!glfwWindowShouldClose(application->get_window())) {
			application->on_update();
		}
	}

	return 0;
}