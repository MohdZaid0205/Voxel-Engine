#pragma once

#include "api.hpp"
#include "logging.hpp"

#define ATTEMPT_COLOR_TO 0x6666ff00
#define ATTEMPT_COLOR_PASS 0x66ff6600
#define ATTEMPT_COLOR_FAIL 0xff666600
#define ATTEMPT_COLOR_WARN 0xffff6600

namespace Engine {

	// EXCEPTIONS AND WARNING ----------------------------------------------------------+
	// In general using std::exception adds overhead of creating stack and propagating	|
	// exceptions over the stack and is very resource consuming. Try/catch statements	|
	// introduce unnecessary level of guards that may slowdown the execution speed and	|
	// efficiency of our engine.														|
	// ---------------------------------------------------------------------------------+
	// This module aims to reduce overhead of using exception and make it recoverable.

	// ATTEMPT ::to( do... )

	namespace Attempt {

		struct Status {
			enum { 
				Warning				= 0b01, 
				Error				= 0b10, 
				Recoverable_Warning, 
				Recoverable_Error 
			} type;
			String name;		// .. NAME of WARNING/ERROR
			String mess;		// .. associated MESSAGE
		};

		// constructor for ERRORS and WARNINGS
		struct Status makeWarning				(String name, String message);
		struct Status makeError					(String name, String message);
		struct Status makeRecoverableWarning	(String name, String message);
		struct Status makeRecoverableError		(String name, String message);

		// expected output from an attemptable function


		// RUNNER ----------------------------------------------------------------------+
		// runner is the system that forms the basis of an attempt, runner is inspired	|
		// heavily by transaction pattern, an attempt may or may not be recoverable, and|
		// recoverability is defined as per what type of warning or error is raised by	|
		// the function, transaction always gets prepared but restore only happens if	|
		// underlying error is recoverable.												|
		// -----------------------------------------------------------------------------+

		template<typename Func, typename... Args>
		class Runner {
		private:
			bool _eval = false;
			Func _func;
			std::tuple<Args...> _args;
			std::invoke_result_t<Func, Args...> _result;
		private:
			using Hook = std::function<bool(const String&)>;
		private:
			Hook _prep = [](const String&) { return true; };
			Hook _comp = [](const String&) { return true; };
			Hook _rest = [](const String&) { return true; };
		private:
			std::function<void()> _does_log = [] {};
			std::function<void()> _pass_log = [] {};
			std::function<void()> _warn_log = [] {};
			std::function<void()> _fail_log = [] {};
		public:
			explicit Runner(Func func, Args... args);
		public:
			Runner& prepare (Hook func);	// register _prep
			Runner& restore (Hook func);	// register _rest
			Runner& complete(Hook func);	// register _comp
		public:
			template<typename... FArgs> Runner& does(FArgs&&... args) noexcept;
			template<typename... FArgs> Runner& pass(FArgs&&... args) noexcept;
			template<typename... FArgs> Runner& warn(FArgs&&... args) noexcept;
			template<typename... FArgs> Runner& fail(FArgs&&... args) noexcept;
		public:
			// Invoke and get the return value/result if evaluation succeeded
			std::invoke_result_t<Func, Args...> execute(const String& context = "Attempt");
		};

		// Attempt::to( do, arguments... ).<chain>;
		template<typename Func, typename... Args>
		Runner<std::decay_t<Func>, std::decay_t<Args>...> to(Func&& func, Args&&... args);
	};

	template<typename T> using Expected = std::expected<T, Attempt::Status>;
	template<typename T> using Unexpected = std::unexpected<T>;
}

#pragma region Engine::Attempt Implementation

template<typename Func, typename ...Args>
inline Engine::Attempt::Runner<Func, Args...>::Runner(Func func, Args... args)
	: _func(std::move(func)), _args(std::move(args)...) {}

template<typename Func, typename ...Args>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::prepare(Hook func) {
	_prep = std::move(func);
	return *this;
}

template<typename Func, typename ...Args>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::restore(Hook func) {
	_rest = std::move(func);
	return *this;
}

template<typename Func, typename ...Args>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::complete(Hook func) {
	_comp = std::move(func);
	return *this;
}


template<typename Func, typename ...Args>
template<typename ...FArgs>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::does(FArgs&& ...args) noexcept {
	_does_log = [...args = std::forward<FArgs>(args)]() mutable {
		Engine::Console::Attempt(__get_highlight<HIG>("TO", ATTEMPT_COLOR_TO, ATTEMPT_COLOR_TO), args...);
		Engine::Console::__current_indentation += 1;
		};
	return *this;
}

template<typename Func, typename ...Args>
template<typename ...FArgs>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::pass(FArgs&& ...args) noexcept {
	_pass_log = [...args = std::forward<FArgs>(args)]() mutable {
		Engine::Console::__current_indentation -= 1;
		Engine::Console::Attempt(__get_highlight<HIG>("PASS", ATTEMPT_COLOR_PASS, ATTEMPT_COLOR_PASS), args...);
		};
	return *this;
}

template<typename Func, typename ...Args>
template<typename ...FArgs>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::warn(FArgs&& ...args) noexcept {
	_warn_log = [...args = std::forward<FArgs>(args)]() mutable {
		Engine::Console::__current_indentation -= 1;
		Engine::Console::Attempt(__get_highlight<HIG>("WARN", ATTEMPT_COLOR_WARN, ATTEMPT_COLOR_WARN), args...);
		};
	return *this;
}

template<typename Func, typename ...Args>
template<typename ...FArgs>
inline Engine::Attempt::Runner<Func, Args...>&
Engine::Attempt::Runner<Func, Args...>::fail(FArgs&& ...args) noexcept {
	_fail_log = [...args = std::forward<FArgs>(args)]() mutable {
		Engine::Console::__current_indentation -= 1;
		Engine::Console::Attempt(__get_highlight<HIG>("FAIL", ATTEMPT_COLOR_FAIL, ATTEMPT_COLOR_FAIL), args...);
		};
	return *this;
}

template<typename Func, typename ...Args>
inline std::invoke_result_t<Func, Args...>
Engine::Attempt::Runner<Func, Args...>::execute(const String& context) {

	_does_log();

	if (!_prep(context)) {
		Engine::Console::Error("[A] ->"_D, "PreparationPhaseFailed"_B);
		Engine::Console::Error("[A] ->"_D, "Transaction aborted before execution as PreperationPhaseFailed"_D);
		_fail_log();

		return std::unexpected(Engine::Attempt::makeError("PreparationPhaseFailed", "The preparation hook returned false."));
	}


	_result = std::apply(_func, std::move(_args));
	_eval = true;

	if (_result.has_value()) {
		if (!_comp(context)) {
			Engine::Console::Error("[A] ->"_D, "CompletionHookFailed"_B);
			Engine::Console::Error("[A] ->"_D, "Main task succeeded, cleanup failed as CompletionHookFailed"_D);
			_fail_log();

			return std::unexpected(Engine::Attempt::makeError("CompletionHookFailed", "The completion hook returned false."));
		}
		_pass_log();
	}
	else {
		const auto& err = _result.error();

		if (err.type == Status::Warning || err.type == Status::Recoverable_Warning) {
			_warn_log();
			Engine::Console::Warn("[A] ->"_D, err.name);
			if (!err.mess.empty()) { Engine::Console::Warn("[A] ->"_D, err.mess); }
		}
		else {
			_fail_log();
			Engine::Console::Error("[A] ->"_D, err.name);
			if (!err.mess.empty()) { Engine::Console::Error("[A] ->"_D, err.mess); }
		}

		if (err.type == Status::Recoverable_Error || err.type == Status::Recoverable_Warning) {
			if (!_rest(err.name)) {
				Engine::Console::Error("[A] ->"_D, "RecoveryHookFailed"_B);
				Engine::Console::Error("[A] ->"_D, "The system failed to restore its previous state."_D);

				return std::unexpected(Engine::Attempt::makeError("RecoveryHookFailed", "The recovery hook returned false."));
			}
			else {
				Engine::Console::Info("[A] ->"_D, "Recovery restored the program state."_D);
			}
		}
	}

	return _result;
}

template<typename Func, typename... Args>
inline Engine::Attempt::Runner<std::decay_t<Func>, std::decay_t<Args>...>
Engine::Attempt::to(Func&& func, Args&&... args) {
	return Runner<std::decay_t<Func>, std::decay_t<Args>...>(
		std::forward<Func>(func), std::forward<Args>(args)...);
}

#pragma endregion
