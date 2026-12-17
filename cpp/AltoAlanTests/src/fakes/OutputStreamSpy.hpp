#ifndef OutputStreamSpy_hpp
#define OutputStreamSpy_hpp

#include <ostream>
#include <sstream>


class OutputStreamSpy : public std::ostream {
private:
  class CountingBuffer : public std::stringbuf {
  public:
    int flushes = 0;

  protected:
    int sync() override {
      flushes++;
      return std::stringbuf::sync();
    }
  };

  CountingBuffer _buffer;

public:
  OutputStreamSpy() :
    std::ostream(nullptr)
  {
    rdbuf(&_buffer);
  }

  int flushes() const {
    return _buffer.flushes;
  }

  std::string str() const {
    return _buffer.str();
  }
};


#endif
