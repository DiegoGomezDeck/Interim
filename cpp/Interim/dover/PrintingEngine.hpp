#ifndef PrintingEngine_hpp
#define PrintingEngine_hpp


class PrintingEngine {
public:
  virtual ~PrintingEngine() {
  }

  virtual void externalCommand1(int value) = 0;

  virtual bool printMode() const = 0;

  virtual bool scanLine() = 0;

  virtual unsigned short statusWord(int word) const = 0;

};


#endif
