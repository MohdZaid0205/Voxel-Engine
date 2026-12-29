#pragma once

#include "api.hpp"
#include "logging.hpp"
#include "exceptions.hpp"
#include "engine.hpp"

namespace Engine {

	class Application {

	protected:
		String _application_title;
		u32 _application_x;
		u32 _application_y;
		u32 _application_w;
		u32 _application_h;
		GLFWwindow* _application_pointer;

	public:
		Application(String title, u32 x, u32 y, u32 w, u32 h);
		Application(String title, u32 w, u32 h);
	
	public:
		virtual ~Application() = 0;

	public:
		String get_title();
		u32 get_x();
		u32 get_y();
		u32 get_w();
		u32 get_h();
		GLFWwindow* get_window();

	public:
		void set_title(String title);
		void set_x(u32 value);
		void set_y(u32 value);
		void set_w(u32 value);
		void set_h(u32 value);
	
	public:
		virtual void on_update() = 0;

	private:
		void (*_application_x_callback)(u32);
		void (*_application_y_callback)(u32);
		void (*_application_w_callback)(u32);
		void (*_application_h_callback)(u32);

	};
	
#pragma region Exceptions and Warning
	Engine::Attempt::Status ApplicationCreationException(String message);
	Engine::Attempt::Status ApplicationUpdationException(String message);
#pragma endregion

#pragma region Application subclassing creation API
	// ENGINE_API Expected<Application*> create_application();
	extern Expected<Application*> create_application();
#pragma endregion

}