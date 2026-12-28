#include "LogSink_Emscripten.hpp"

#include <emscripten/val.h>


void LogSink_Emscripten::write(const std::string& line) {
  emscripten::val::global("console").call<void>("log", line);
}
