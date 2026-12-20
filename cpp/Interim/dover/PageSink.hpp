#ifndef PageSink_hpp
#define PageSink_hpp

#include "dover/PrintedPage.hpp"


class PageSink {
public:
  virtual ~PageSink() {
  }

  virtual void pagePrinted(const PrintedPage& page) = 0;

};


#endif
