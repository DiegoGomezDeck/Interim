#include "InterimMachine.hpp"


InterimMachine::InterimMachine(MillisClock* clock) :
  _clock(clock)
{
}

void InterimMachine::showWhatItStartsWith(const InterimSession& session) {
  const PrintTray& tray = session.printTray();
  showPower(!session.isOff());
  for (int index = 0; index < tray.pages(); index++) {
    showSheet(index + 1, tray.page(index));
  }
}

double InterimMachine::nowMillis() {
  return _clock->nowMillis();
}

void InterimMachine::pagePrinted(const PrintTray& tray) {
  const int last = tray.pages();
  showSheet(last, tray.page(last - 1));
}
