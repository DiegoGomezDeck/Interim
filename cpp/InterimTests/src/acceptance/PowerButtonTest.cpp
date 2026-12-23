#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/MillisClockFake.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "session/InterimSession.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <sstream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_GAMES    = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const long long EXECUTIVE_CYCLES = 80000000;
static const long long HUNG_CYCLES      = 99000000;
static const long long TYPED_CYCLES     = 15000000;

static void runUntil(InterimSession* session, long long cycle) {
  while (session->cycles() < cycle) {
    session->cycle();
  }
}

static std::vector<unsigned short> screenOf(const InterimSession& session) {
  std::vector<unsigned short> words;
  for (int scanline = 0; scanline < session.screen()->height(); scanline++) {
    for (int word = 0; word < session.screen()->scanlineWords(); word++) {
      words.push_back(session.screen()->word(scanline, word));
    }
  }
  return words;
}

static void writeScreen(InterimSession* session, const std::string& png) {
  const std::string path = InterimOutputs::path(png);
  FrameBufferPNGFile::write(path, session->machine()->frameBuffer());
  MESSAGE("the screen at microcycle " << session->cycles() << " is in " << path);
}

TEST_CASE("InterimSession powered off and on brings back the Executive of an Alto that NakedLady of games.dsk hung: hung, it answers nothing typed; on again, at microcycle 80000000 its screen is that of the first boot, and it answers what is typed (build/InterimTests/power-hung.png, power-on-again.png)" * doctest::skip(WITHOUT_GAMES)) {
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  const ROMFolderPROMs       proms = AltoPROMs::of(system);
  DiskPackFile               pack(AltoIIDisks::path("games.dsk"));
  std::ostringstream         out;
  MillisClockFake            clock;
  ConsoleSessionHost         host(&clock, out);
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.loadPack(DiskUnit::DP0, &pack);
  runUntil(&session, EXECUTIVE_CYCLES);
  const std::vector<unsigned short> executive = screenOf(session);
  writeScreen(&session, "power-first-boot.png");
  session.input()->paste("nakedlady\n");
  runUntil(&session, HUNG_CYCLES);
  const std::vector<unsigned short> hung = screenOf(session);
  writeScreen(&session, "power-hung.png");
  CHECK(hung != executive);
  session.input()->paste("xyz");
  runUntil(&session, HUNG_CYCLES + TYPED_CYCLES);
  CHECK(screenOf(session) == hung);
  session.powerOff();
  session.powerOn();
  runUntil(&session, EXECUTIVE_CYCLES);
  writeScreen(&session, "power-on-again.png");
  CHECK(screenOf(session) == executive);
  session.input()->paste("xyz");
  runUntil(&session, EXECUTIVE_CYCLES + TYPED_CYCLES);
  CHECK(screenOf(session) != executive);
}

TEST_SUITE_END();
