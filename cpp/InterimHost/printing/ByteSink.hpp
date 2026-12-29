#ifndef ByteSink_hpp
#define ByteSink_hpp


class ByteSink {
public:
  virtual ~ByteSink() {
  }

  virtual void add(int value) = 0;

};


#endif
