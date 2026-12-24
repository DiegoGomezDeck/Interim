#ifndef InkedSheets_hpp
#define InkedSheets_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "printing/PrintedPageRows.hpp"

#include <vector>


class InkedSheets : public PageSink {
private:
  std::vector<std::vector<unsigned char>> _sheets;
  std::vector<int>                        _bitsPerInch;

public:
  InkedSheets() :
    _sheets(),
    _bitsPerInch()
  {
  }

  void pagePrinted(const PrintedPage& page) override {
    _sheets.push_back(PrintedPageRows::of(page));
    _bitsPerInch.push_back(page.bitsPerInch());
  }

  int count() const {
    return (int) _sheets.size();
  }

  int bitsPerInch(int sheet) const {
    return _bitsPerInch[(size_t) sheet];
  }

  const std::vector<unsigned char>& rows(int sheet) const {
    return _sheets[(size_t) sheet];
  }

  int ink(int sheet) const {
    return inkIn(sheet, 0, 0, PrintedPageRows::HEIGHT, PrintedPageRows::WIDTH);
  }

  int inkIn(int sheet, int top, int left, int height, int width) const {
    int ink = 0;
    for (int row = top; row < top + height; row++) {
      for (int column = left; column < left + width; column++) {
        ink += (rows(sheet)[(size_t) (row * PrintedPageRows::ROW_BYTES + column / 8)] & (0x80 >> (column % 8))) == 0 ? 1 : 0;
      }
    }
    return ink;
  }

};


#endif
