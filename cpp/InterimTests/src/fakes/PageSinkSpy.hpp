#ifndef PageSinkSpy_hpp
#define PageSinkSpy_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"

#include <vector>


class PageSinkSpy : public PageSink {
private:
  std::vector<std::vector<unsigned short> > _pages;
  std::vector<int>                          _bitsPerInch;

public:
  PageSinkSpy() :
  _pages(),
  _bitsPerInch()
  {
  }

  int bitsPerInch(int page) const {
    return _bitsPerInch[(size_t) page];
  }

  int pages() const {
    return (int) _pages.size();
  }

  unsigned short word(int page, int scanLine, int word) const {
    return _pages[(size_t) page][(size_t) (scanLine * PrintedPage::SCANLINE_WORDS + word)];
  }

  void pagePrinted(const PrintedPage& page) override {
    std::vector<unsigned short> words;
    for (int scanLine = 0; scanLine < PrintedPage::SCANLINES; scanLine++) {
      for (int word = 0; word < PrintedPage::SCANLINE_WORDS; word++) {
        words.push_back(page.word(scanLine, word));
      }
    }
    _pages.push_back(words);
    _bitsPerInch.push_back(page.bitsPerInch());
  }

};


#endif
