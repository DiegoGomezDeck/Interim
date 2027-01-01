#ifndef PrintingEngineFake_hpp
#define PrintingEngineFake_hpp

#include "dover/PrintedPage.hpp"
#include "dover/PrintingEngine.hpp"

#include <memory>


class PrintingEngineFake : public PrintingEngine {
private:
  bool                         _printMode;
  int                          _scanLines;
  std::unique_ptr<PrintedPage> _page;

public:
  PrintingEngineFake() :
  _printMode(false),
  _scanLines(0),
  _page(new PrintedPage())
  {
  }

  const PrintedPage& page() const {
    return *_page;
  }

  void externalCommand1(int value) override {
    _printMode = true;
  }

  bool printMode() const override {
    return _printMode;
  }

  bool scanLine() override {
    _scanLines++;
    return _scanLines == 1;
  }

  bool feedsSheet() const override {
    return true;
  }

  void videoOn(int bitClock) override {
  }

  void video(int scanLine, int word, unsigned short data) override {
    _page->setWord(scanLine, word, data);
  }

  void videoOff() override {
  }

  unsigned short statusWord(int word) const override {
    return 0;
  }

};


#endif
