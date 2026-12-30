#include "logging.hpp"

Engine::i32 Engine::Console::__current_indentation = 0;

Engine::String Engine::__fg_color_hex_to_ansi(Color val) {
	u32 r = (val >> 24) & 0xff;
	u32 g = (val >> 16) & 0xff;
	u32 b = (val >> 8) & 0xff;
	return std::format("\x1b[38;2;{};{};{}m", r, g, b);
}

Engine::String Engine::__bg_color_hex_to_ansi(Color val) {
	u32 r = (val >> 24) & 0xff;
	u32 g = (val >> 16) & 0xff;
	u32 b = (val >> 8) & 0xff;
	return std::format("\x1b[48;2;{};{};{}m", r, g, b);
}

template<Engine::LogPriority P>
Engine::String Engine::__get_banner(String of, Color fg, Color bg, Color xx) {
	switch (P)
	{
	case Engine::LOW:
		return std::format("{}[{}]{}", __fg_color_hex_to_ansi(xx), of, "\x1b[0m");
	case Engine::MED:
		return std::format("{}[{}]{}", __fg_color_hex_to_ansi(fg), of, "\x1b[0m");
	case Engine::HIG:
		return std::format("{}{}[{}]{}", __fg_color_hex_to_ansi(0), __bg_color_hex_to_ansi(bg), of, "\x1b[0m");
	default:
		return std::format("{}[{}]{}", "", of, "");
	}
}

template<Engine::LogPriority P>
Engine::String Engine::__get_highlight(String on, Color highlight, Color xx) {
	switch (P)
	{
	case Engine::LOW:
		return std::format("{}{}{}", __fg_color_hex_to_ansi(xx), on, "\x1b[0m");
	case Engine::MED:
		return std::format("{}{}{}", __fg_color_hex_to_ansi(xx), on, "\x1b[0m");
	case Engine::HIG:
		return std::format("{}{}{}", __fg_color_hex_to_ansi(highlight), on, "\x1b[0m");
	default:
		return std::format("{}{}{}", "", on, "");
	}
}

template Engine::String Engine::__get_banner<Engine::LOW>(String, Color, Color, Color);
template Engine::String Engine::__get_banner<Engine::MED>(String, Color, Color, Color);
template Engine::String Engine::__get_banner<Engine::HIG>(String, Color, Color, Color);

template Engine::String Engine::__get_highlight<Engine::LOW>(String, Color, Color);
template Engine::String Engine::__get_highlight<Engine::MED>(String, Color, Color);
template Engine::String Engine::__get_highlight<Engine::HIG>(String, Color, Color);

Engine::String operator""_H(const char* str, Engine::u64 len) {
	return std::format("<%@H>{}</%@H>", str);
}

Engine::String operator""_B(const char* str, Engine::u64 len) {
	return std::format("\x1b[1m{}\x1b[22m", str);
}

Engine::String operator""_D(const char* str, Engine::u64 len) {
	return std::format("\x1b[2m{}\x1b[22m", str);
}

Engine::String operator""_I(const char* str, Engine::u64 len) {
	return std::format("\x1b[3m{}\x1b[23m", str);
}

Engine::String operator""_U(const char* str, Engine::u64 len) {
	return std::format("\x1b[4m{}\x1b[24m", str);
}