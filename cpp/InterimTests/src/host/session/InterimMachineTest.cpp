#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "dover/PrintedPage.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "session/InterimMachine.hpp"
#include "session/InterimSession.hpp"
#include "session/MillisClock.hpp"
#include "session/PrintTray.hpp"
#include "session/Speed.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <memory>
#include <string>
#include <vector>


static const int    FIRST_DPI    = 300;
static const int    SECOND_DPI   = 350;
static const double NOON_MILLIS  = 43200000;

class NoonClock : public MillisClock {
public:
  double nowMillis() override {
    return NOON_MILLIS;
  }

};

class InterimMachineSpy : public InterimMachine {
public:
  std::vector<std::string> shown;

  explicit InterimMachineSpy(MillisClock* clock) :
    InterimMachine(clock),
    shown()
  {
  }

  void showFrame() override {
  }

  void showSpeed(const Speed& speed) override {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
  }

  void showHalt(const std::string& reason, long long cycles) override {
  }

  void showPower(bool on) override {
    shown.push_back(on ? "on" : "off");
  }

  void showSheet(int number, const PrintedPage& sheet) override {
    shown.push_back("sheet " + std::to_string(number) + " at " + std::to_string(sheet.bitsPerInch()));
  }

};

class InterimMachineRig {
private:
  NoonClock                  _clock;
  const PROMImagesFake       _proms;
  const AltoIIXMSystem       _system;
  const OneKRAMConfiguration _controlMemory;

public:
  InterimMachineSpy machine;
  InterimSession    session;

  InterimMachineRig() :
    _clock(),
    _proms(AltoIIPROMImagesFake::running()),
    _system(),
    _controlMemory(),
    machine(&_clock),
    session(&_proms, &_system, &_controlMemory, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &machine)
  {
  }

  void putBackSheetAt(int bitsPerInch) {
    session.putBackInPrintTray(*sheetAt(bitsPerInch));
  }

  static std::unique_ptr<PrintedPage> sheetAt(int bitsPerInch) {
    std::unique_ptr<PrintedPage> sheet = std::make_unique<PrintedPage>();
    sheet->setBitsPerInch(bitsPerInch);
    return sheet;
  }

};

TEST_CASE("InterimMachine shows its power, then the sheets that its Alto starts with, in order") {
  InterimMachineRig rig;
  rig.putBackSheetAt(FIRST_DPI);
  rig.putBackSheetAt(SECOND_DPI);

  rig.machine.showWhatItStartsWith(rig.session);

  CHECK(rig.machine.shown == std::vector<std::string>{"on", "sheet 1 at 300", "sheet 2 at 350"});
}

TEST_CASE("InterimMachine shows only its power when its Alto starts with no sheets") {
  InterimMachineRig rig;

  rig.machine.showWhatItStartsWith(rig.session);

  CHECK(rig.machine.shown == std::vector<std::string>{"on"});
}

TEST_CASE("InterimMachine shows that it is off when its Alto waits for its power button") {
  InterimMachineRig rig;
  rig.session.powerOff();

  rig.machine.showWhatItStartsWith(rig.session);

  CHECK(rig.machine.shown == std::vector<std::string>{"off"});
}

TEST_CASE("InterimMachine shows only the last sheet of the tray when a page is printed") {
  NoonClock         clock;
  InterimMachineSpy machine(&clock);
  PrintTray         tray(&machine);

  tray.pagePrinted(*InterimMachineRig::sheetAt(FIRST_DPI));
  tray.pagePrinted(*InterimMachineRig::sheetAt(SECOND_DPI));

  CHECK(machine.shown == std::vector<std::string>{"sheet 1 at 300", "sheet 2 at 350"});
}

TEST_CASE("InterimMachine tells the time of the clock it is given") {
  NoonClock         clock;
  InterimMachineSpy machine(&clock);

  CHECK(machine.nowMillis() == NOON_MILLIS);
}
