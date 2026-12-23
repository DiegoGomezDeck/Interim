#ifndef AltoActivityChecks_hpp
#define AltoActivityChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>


class AltoActivityChecks {
private:
  static const std::string READ_ACTIVITY;
  static const std::string RECORD_ACTIVITY;
  static const std::string TELL_ACTIVITIES;
  static const std::string IDLE_FRAME;
  static const std::string BUSY_FRAME;
  static const std::string HALTED_FRAME;
  static const std::string TRIDENT_FRAME;
  static const int         BOOT_CYCLES = 60000000;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testCardShowsWhatTheHardwareOfItsAltoDoesWhileItBoots(Report& report) const;

  void testCardDrawsTheFramesOfItsAltoOnlyWhileItIsOpen(Report& report) const;

  void testCardShowsAFrameInFull(Report& report) const;

  void testCardKeepsItsPartsStillAsTheActivityChanges(Report& report) const;

  void testCardShowsTheTridentDrivesOfItsAlto(Report& report) const;

  static JSON told(const Room& room, int machine, const std::string& frames);

public:
  explicit AltoActivityChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
