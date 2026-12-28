#include "engine.hpp"

bool Engine::Startup::Flags::isGlfwInit = false;
bool Engine::Startup::Flags::isGladInit = false;
bool Engine::Startup::Flags::isWindInit = false;

#pragma region Startup Initilization Implementation

Engine::Expected<bool> initGlfw() {
	// TODO: ...
}

Engine::Expected<bool> initGlad() {
	// TODO: ...
}

Engine::Expected<bool> initWind() {
	// TODO: ...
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
