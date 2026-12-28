#ifndef LogSinkSpy_hpp
#define LogSinkSpy_hpp

#include "log/LogSink.hpp"

#include <string>
#include <vector>


class LogSinkSpy : public LogSink {
private:
  std::vector<std::string> _lines;

public:
  const std::vector<std::string>& lines() const {
    return _lines;
  }

  void write(const std::string& line) override {
    _lines.push_back(line);
  }

};


#endif
