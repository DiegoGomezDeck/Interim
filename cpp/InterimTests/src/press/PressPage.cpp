#include "PressPage.hpp"

#include "press/PressEntity.hpp"

#include <vector>


PressPage::PressPage(const PressFile& press, const PressPart& part) :
  _press(press),
  _part(part)
{
}

void PressPage::show(const PressWidths& widths, PressMarks& marks) const {
  std::vector<int> ends;
  for (int end = _part.records * RECORD_WORDS - _part.padding; _press.word(_part.start, end - 1) != 0; end -= _press.word(_part.start, end - 1)) {
    ends.insert(ends.begin(), end);
  }
  for (const int end : ends) {
    PressEntity entity(_press, _part.start, end - _press.word(_part.start, end - 1), end);
    entity.show(widths, marks);
  }
}
