#include "engine.hpp"

bool Engine::Startup::Flags::isGlfwInit = false;
bool Engine::Startup::Flags::isGladInit = false;
bool Engine::Startup::Flags::isWindInit = false;

#pragma region Startup Initilization Implementation

Engine::Expected<bool> Engine::Startup::initGlfw() {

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

	// TODO: wrap init into an attempt
	if (!Engine::Startup::Flags::isGlfwInit)
		Engine::Startup::initGlfw();

	if (!Engine::Startup::Flags::isGlfwInit)
		return Engine::Unexpected(
			Engine::Startup::GladInitilizationException("glad requires glfw initilization"_B)
		);

	// TODO: wrap init into an attempt
	if (!Engine::Startup::Flags::isWindInit)
		Engine::Startup::initWind();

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

Engine::Expected<bool> initGlad() {
	// TODO: ...
	return false;
}

Engine::Expected<bool> initWind() {
	// TODO: ...
	return false;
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
