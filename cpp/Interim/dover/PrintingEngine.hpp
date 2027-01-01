#ifndef PrintingEngine_hpp
#define PrintingEngine_hpp


class PrintingEngine {
public:
  virtual ~PrintingEngine() {
  }

  virtual void externalCommand1(int value) = 0;

  virtual bool printMode() const = 0;

  virtual bool scanLine() = 0;

  virtual bool feedsSheet() const = 0;

  virtual void videoOn(int bitClock) = 0;

  virtual void video(int scanLine, int word, unsigned short data) = 0;

  virtual void videoOff() = 0;

  virtual unsigned short statusWord(int word) const = 0;

};


#endif
