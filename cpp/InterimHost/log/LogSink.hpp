#ifndef LogSink_hpp
#define LogSink_hpp

#include <string>


class LogSink {
public:
  virtual ~LogSink() {
  }

  virtual void write(const std::string& line) = 0;

};


#endif
