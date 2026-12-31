#include "PageQueue.hpp"


PageQueue::PageQueue() :
  _pages()
{
}

PageQueue::~PageQueue() {
  for (PrintedPage* const page : _pages) {
    delete page;
  }
}

void PageQueue::pagePrinted(const PrintedPage& page) {
  _pages.push_back(new PrintedPage(page));
}

void PageQueue::deliverTo(PageSink* sink) {
  for (PrintedPage* const page : _pages) {
    sink->pagePrinted(*page);
    delete page;
  }
  _pages.clear();
}
