#ifndef PageQueue_hpp
#define PageQueue_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"

#include <vector>


class PageQueue : public PageSink {
private:
  std::vector<PrintedPage*> _pages;

public:
  PageQueue();

  PageQueue(const PageQueue&) = delete;

  PageQueue& operator=(const PageQueue&) = delete;

  ~PageQueue();

  void pagePrinted(const PrintedPage& page) override;

  void deliverTo(PageSink* sink);

};


#endif
