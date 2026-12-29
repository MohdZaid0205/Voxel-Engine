#pragma once

#include "api.hpp"
#include "logging.hpp"
#include "exceptions.hpp"

#define DEFAULT_W 200
#define DEFAULT_H 125
#define DEFAULT_T "Voxel Engine"

namespace Engine {

	namespace Startup {

		namespace Flags {
			extern bool isGlfwInit;
			extern bool isGladInit;
			extern bool isWindInit;
		}

#pragma region Startup Initilization
		Expected<bool> initGlfw();
		Expected<bool> initGlad();
		Expected<bool> initWind(GLFWwindow** into);
#pragma endregion
	
#pragma region Initlization Exceptions
		Attempt::Status GlfwInitilizationException(String message);
		Attempt::Status GladInitilizationException(String message);
		Attempt::Status WindInitilizationException(String message);
#pragma endregion

	}

}
