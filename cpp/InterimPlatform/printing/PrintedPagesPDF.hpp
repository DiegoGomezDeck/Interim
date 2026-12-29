#ifndef PrintedPagesPDF_hpp
#define PrintedPagesPDF_hpp

#include "dover/PrintedPage.hpp"

#include <vector>


class PrintedPagesPDF {
public:
  static std::vector<unsigned char> encode(const std::vector<const PrintedPage*>& pages);

};


#endif
