#pragma once

#include "api.hpp"
#include "logging.hpp"
#include "exceptions.hpp"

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
		Expected<bool> initWind();
#pragma endregion
	
#pragma region Initlization Exceptions
		Attempt::Status GlfwInitilizationException(String message);
		Attempt::Status GladInitilizationException(String message);
		Attempt::Status WindInitilizationException(String message);
#pragma endregion

	}

}
