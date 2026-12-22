#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFile.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <stddef.h>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_IFS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("IFS.dsk");

class AltoIIXMPROMs : public PROMImages {
private:
  static constexpr const char* NEW_DISPATCH_PROM = "ACSOURCE.NEW";
  static constexpr const char* OLD_DISPATCH_PROM = "ACSOURCE.OLD";

  const PROMImageFiles _altoII;
  const PROMImageFiles _dispatch;

  const PROMImageFiles& filesOf(const std::string& prom) const {
    return prom == NEW_DISPATCH_PROM || prom == OLD_DISPATCH_PROM ? _dispatch : _altoII;
  }

public:
  AltoIIXMPROMs() :
    _altoII(AltoIIPROMs::folder()),
    _dispatch(AltoIIPROMs::dispatchFolder())
  {
  }

  int size(const std::string& prom) const override {
    return filesOf(prom).size(prom);
  }

  unsigned int read(const std::string& prom, int address) const override {
    return filesOf(prom).read(prom, address);
  }

};

class SilentSessionHost : public InterimSessionHost {
private:
  double _nowMillis;

public:
  SilentSessionHost() :
    _nowMillis(0)
  {
  }

  void elapse(double millis) {
    _nowMillis += millis;
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void showFrame() override {
  }

  void showSpeed(const Speed& speed) override {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
  }

  void showHalt(const std::string& reason, long long cycles) override {
  }

  void pagePrinted(const PrintTray& tray) override {
  }

};

struct TimedPaste {
  long long   cycle;
  std::string text;
};

TEST_CASE("InterimSession built with a Trident board loads a pack into its drive 0, as the hosts do for a run that names Trident drives: TFU CERTIFY 1, pasted at the Executive of IFS.dsk at microcycle 100000000 and confirmed with OK at 200000000, writes data records of the blank T-80 pack in drive 0 by 300000000" * doctest::skip(WITHOUT_IFS)) {
  const double                  stepMillis = 20;
  const long long               cycles     = 300000000;
  const std::vector<TimedPaste> pasted     = {{100000000, "tfu certify 1\n"}, {200000000, "ok"}};
  const AltoIIXMPROMs           proms;
  const AltoIIXMSystem          altoIIXM;
  const OneKRAMConfiguration    controlRAM;
  DiskPackFile                  ifs(AltoIIDisks::goodDiabloPath("IFS.dsk"));
  TridentPackFile               blank(PackGeometry::T80);
  const size_t                  blankBytes = blank.heldBytes();
  SilentSessionHost             host;
  InterimSession                session(&proms, &altoIIXM, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::CONNECTED, OrbitBoard::NONE, &host);
  size_t                        nextPasted = 0;
  session.loadPack(DiskUnit::DP0, &ifs);
  session.loadTridentPack(0, &blank);
  session.step();
  while (session.cycles() < cycles && !session.isHalted()) {
    if (nextPasted < pasted.size() && session.cycles() >= pasted[nextPasted].cycle) {
      session.input()->paste(pasted[nextPasted].text);
      nextPasted++;
    }
    host.elapse(stepMillis);
    session.step();
  }
  CHECK_FALSE(session.isHalted());
  CHECK(blank.heldBytes() > blankBytes);
}

TEST_SUITE_END();
