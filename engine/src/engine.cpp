#include "engine.hpp"

bool Engine::Startup::Flags::isGlfwInit = false;
bool Engine::Startup::Flags::isGladInit = false;
bool Engine::Startup::Flags::isWindInit = false;

#pragma region Startup Initilization Implementation

Engine::Expected<bool> Engine::Startup::initGlfw() {

	ENABLE_TRACE();

	if (!Engine::Startup::Flags::isGlfwInit) {
		if (!glfwInit())
			return Engine::Unexpected(
				Engine::Startup::GlfwInitilizationException("glfwInit() returned false"_B)
			);
		else
			Engine::Startup::Flags::isGlfwInit = true;
	}
		
	return Engine::Startup::Flags::isGlfwInit;
}

Engine::Expected<bool> Engine::Startup::initGlad() {

	ENABLE_TRACE();

	// TODO: wrap init into an attempt
	if (!Engine::Startup::Flags::isGlfwInit)
		auto init_glfw = Engine::Attempt::to(Engine::Startup::initGlfw)
			.does("Engine::Startup::initGlfw"_D)
			.pass("Engine::Startup::initGlfw"_D)
			.fail("Engine::Startup::initGlfw"_D)
			.execute();

	if (!Engine::Startup::Flags::isGlfwInit)
		return Engine::Unexpected(
			Engine::Startup::GladInitilizationException("glad requires glfw initilization"_B)
		);

	// TODO: wrap init into an attempt
	if (!Engine::Startup::Flags::isWindInit)
		auto init_wind = Engine::Attempt::to(Engine::Startup::initWind, nullptr)
			.does("Engine::Startup::initWind(nullptr)"_D)
			.pass("Engine::Startup::initWind(nullptr)"_D)
			.fail("Engine::Startup::initWind(nullptr)"_D)
			.execute();

	if (!Engine::Startup::Flags::isWindInit)
		return Engine::Unexpected(
			Engine::Startup::GladInitilizationException("glad requires window initilization"_B)
		);

	if (!Engine::Startup::Flags::isGladInit) {
		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
			return Engine::Unexpected(
				Engine::Startup::GladInitilizationException("gladLoad() returned false"_B)
			);
		else
			Engine::Startup::Flags::isGladInit = true;
}

	return Engine::Startup::Flags::isGladInit;
}

Engine::Expected<bool> Engine::Startup::initWind(GLFWwindow** container) {
	
	ENABLE_TRACE();

	if (!container)
		return Engine::Startup::Flags::isWindInit;

	*container = glfwCreateWindow(DEFAULT_W, DEFAULT_H, DEFAULT_T, nullptr, nullptr);
	
	if (*container) {
		Engine::Startup::Flags::isWindInit = true;
		glfwMakeContextCurrent(*container);
	} else
		return Engine::Unexpected(
			Engine::Startup::WindInitilizationException("glfwCreateWindow() returned NULL"_B)
		);

	return Engine::Startup::Flags::isWindInit;
}

#pragma endregion

#pragma region Startup Initilization Exceptions

Engine::Attempt::Status Engine::Startup::GlfwInitilizationException(String message) {
	return Engine::Attempt::makeError("GlfwInitilizationException", message);
}

Engine::Attempt::Status Engine::Startup::GladInitilizationException(String message) {
	return Engine::Attempt::makeError("GladInitilizationException", message);
}

Engine::Attempt::Status Engine::Startup::WindInitilizationException(String message) {
	return Engine::Attempt::makeError("WindInitilizationException", message);
}

#pragma endregion
