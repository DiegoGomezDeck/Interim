#ifndef PressPage_hpp
#define PressPage_hpp

#include "press/PressFile.hpp"
#include "press/PressMarks.hpp"
#include "press/PressPart.hpp"
#include "press/PressWidths.hpp"


class PressPage {
private:
  static const int RECORD_WORDS = 256;

  const PressFile& _press;
  const PressPart  _part;

public:
  PressPage(const PressFile& press, const PressPart& part);

  void show(const PressWidths& widths, PressMarks& marks) const;

};


#endif
