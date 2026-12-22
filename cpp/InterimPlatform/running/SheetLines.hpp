#ifndef SheetLines_hpp
#define SheetLines_hpp

#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"

#include <ostream>


class SheetLines : public PageSink {
private:
  std::ostream& _out;
  int           _sheets;

public:
  explicit SheetLines(std::ostream& out);

  void pagePrinted(const PrintedPage& page) override;

};


#endif
