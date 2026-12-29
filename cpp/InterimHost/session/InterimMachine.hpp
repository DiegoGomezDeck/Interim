#ifndef InterimMachine_hpp
#define InterimMachine_hpp

#include "dover/PrintedPage.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"
#include "session/PrintTray.hpp"


class InterimMachine : public InterimSessionHost {
private:
  MillisClock* const _clock;

protected:
  explicit InterimMachine(MillisClock* clock);

public:
  virtual void showPower(bool on) = 0;

  virtual void showSheet(int number, const PrintedPage& sheet) = 0;

  void showWhatItStartsWith(const InterimSession& session);

  double nowMillis();

  void pagePrinted(const PrintTray& tray);

};


#endif
