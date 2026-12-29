#ifndef ByteSinkFake_hpp
#define ByteSinkFake_hpp

#include "printing/ByteSink.hpp"

#include <string>


class ByteSinkFake : public ByteSink {
private:
  std::string _text;

public:
  ByteSinkFake() :
    _text()
  {
  }

  void add(int value) override {
    _text += (char) value;
  }

  const std::string& text() const {
    return _text;
  }

};


#endif
