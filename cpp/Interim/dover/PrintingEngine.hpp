#ifndef PrintingEngine_hpp
#define PrintingEngine_hpp


class PrintingEngine {
public:
  virtual ~PrintingEngine() {
  }

  virtual unsigned short statusWord(int word) const = 0;

};


#endif
