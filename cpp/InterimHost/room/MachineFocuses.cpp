#include "MachineFocuses.hpp"


MachineFocuses::MachineFocuses(MachineFocus* first) :
  _focuses({ first })
{
}

void MachineFocuses::add(MachineFocus* focus) {
  _focuses.push_back(focus);
}

void MachineFocuses::focus(int machine) {
  for (MachineFocus* focus : _focuses) {
    focus->focus(machine);
  }
}
