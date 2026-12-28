#ifndef LogSink_iOS_hpp
#define LogSink_iOS_hpp

#include "log/LogSink.hpp"

#include <string>


class LogSink_iOS : public LogSink {
public:
  void write(const std::string& line) override;

};


#endif
