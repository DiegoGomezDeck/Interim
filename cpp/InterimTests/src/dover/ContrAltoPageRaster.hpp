#ifndef ContrAltoPageRaster_hpp
#define ContrAltoPageRaster_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class ContrAltoPageRaster {
private:
  static const int BYTE_BITS = 8;
  static const int BYTE      = 0xFF;
  static const int WHITE     = 0177777;

  static unsigned short paperAt(const PrintedPage& page, int row, int word, int rowsLater);

public:
  static std::vector<unsigned char> bytesOf(const PrintedPage& page, int rowsLater);

};


#endif
