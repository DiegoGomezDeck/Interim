#ifndef NoPageSink_hpp
#define NoPageSink_hpp

#include "dover/PageSink.hpp"


class NoPageSink : public PageSink {
public:
  void pagePrinted(const PrintedPage& page);

};


#endif
