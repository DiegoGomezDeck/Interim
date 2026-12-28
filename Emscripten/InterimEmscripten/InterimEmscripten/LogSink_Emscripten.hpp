#ifndef LogSink_Emscripten_hpp
#define LogSink_Emscripten_hpp

#include "log/LogSink.hpp"

#include <string>


class LogSink_Emscripten : public LogSink {
public:
  void write(const std::string& line) override;

};


#endif
