#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/KeySchedule.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "acceptance/PackFileWords.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <memory>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType     ALTO_II_XM;
static const ThreeKRAMConfiguration THREE_K_RAM;

static const bool      WITHOUT_GATEWAY      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("gateway.dsk44");
static const bool      LONG_SKIPPED         = WITHOUT_GATEWAY || !LongAcceptanceTests::requested();
static const int       GATEWAY_HOST_ADDRESS = 1;
static const int       KEY_DOWN_CYCLES      = 200000;
static const int       KEY_UP_CYCLES        = 200000;
static const int       STEP_CYCLES          = 10000;
static const int       INSTALL_CYCLE        = 60000000;
static const int       LONG_DIALOG_CYCLE    = 90000000;
static const int       USER_NAME_CYCLE      = 160000000;
static const int       DISK_NAME_CYCLE      = 210000000;
static const int       PASSWORD_CYCLE       = 260000000;
static const int       INSTALL_SWAT_CYCLE   = 380000000;
static const int       RUN_MESA_CYCLE       = 520000000;
static const int       TYPED_CYCLE          = 600000000;
static const long long TWO_CHECKS_CYCLE     = 5000000000LL;

class MesaGatewayRun {
private:
  const PROMImageFiles                      _proms;
  const MicroInstructionROM                 _rom;
  const ConstantROM                         _constants;
  const NewDispatchPROMFile                 _dispatch;
  DiskPackFile                              _pack;
  InputDevices                              _devices;
  AudioDAC                                  _dac;
  XMMainMemory                              _mainMemory;
  AltoHardware                              _alto;
  std::vector<std::unique_ptr<KeySchedule>> _schedules;
  long long                                 _cycle;

  void playSchedules() {
    if (_cycle > TYPED_CYCLE) {
      return;
    }
    for (const std::unique_ptr<KeySchedule>& schedule : _schedules) {
      schedule->playUntil((int) _cycle);
    }
  }

public:
  MesaGatewayRun() :
    _proms(AltoIIPROMs::folder()),
    _rom(&_proms),
    _constants(&_proms),
    _dispatch(),
    _pack(AltoIIDisks::goodDiabloPath("gateway.dsk44")),
    _devices(),
    _dac(&_devices),
    _mainMemory(&_dac),
    _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM, &THREE_K_RAM, _dispatch.prom(), GATEWAY_HOST_ADDRESS),
    _schedules(),
    _cycle(0)
  {
    _alto.loadPack(DiskUnit::DP0, &_pack);
    _alto.connectMouse(_devices.mouse());
  }

  void typeAt(int cycle, const std::vector<AltoKey>& keys) {
    std::unique_ptr<KeySchedule> schedule(new KeySchedule(&_devices, cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
    for (const AltoKey key : keys) {
      schedule->type(key);
    }
    _schedules.push_back(std::move(schedule));
  }

  void runUntil(long long cycle) {
    for (; _cycle < cycle && !_alto.isHalted(); _cycle += STEP_CYCLES) {
      playSchedules();
      _alto.run(STEP_CYCLES);
    }
  }

  bool isHalted() const {
    return _alto.isHalted();
  }

  std::string typescript() const {
    std::string text;
    for (const unsigned short word : PackFileWords::of(_pack, "Gate.Typescript")) {
      text += (char) (word >> 8);
      text += (char) (word & 0377);
    }
    return text;
  }

  std::string writeScreen(const std::string& file) const {
    const std::string png = InterimOutputs::path(file);
    FrameBufferPNGFile::write(png, _alto.frameBuffer());
    return png;
  }

};

TEST_CASE("The Mesa Alto Gateway of 21-Jun-82 on gateway.dsk44, an Alto II XM with the 3K control RAM as host 1, with \"install\", \"n\", \"museum\", \"gateway\", \"n\", \"installswat\" and \"runmesa gateway\" typed at 60000000, 90000000, 160000000, 210000000, 260000000, 380000000 and 520000000, logs to Gate.Typescript that it is in operation and, by 5000000000, past two of the checks MemoryErrorInfo makes every 300 seconds of MESR's inverted parity error and syndrome, bits 6 and 8-13, no \"Main Memory Error\", as MESR reads no error (MemoryErrorInfo.mesa!3 WatchForMemoryErrors, PrintErrorInfo); written to build/InterimTests/gateway.png" * doctest::skip(LONG_SKIPPED)) {
  MesaGatewayRun run;
  run.typeAt(INSTALL_CYCLE,      { AltoKey::I, AltoKey::N, AltoKey::S, AltoKey::T, AltoKey::A, AltoKey::L, AltoKey::L, AltoKey::RETURN });
  run.typeAt(LONG_DIALOG_CYCLE,  { AltoKey::N });
  run.typeAt(USER_NAME_CYCLE,    { AltoKey::M, AltoKey::U, AltoKey::S, AltoKey::E, AltoKey::U, AltoKey::M, AltoKey::RETURN });
  run.typeAt(DISK_NAME_CYCLE,    { AltoKey::G, AltoKey::A, AltoKey::T, AltoKey::E, AltoKey::W, AltoKey::A, AltoKey::Y, AltoKey::RETURN });
  run.typeAt(PASSWORD_CYCLE,     { AltoKey::N });
  run.typeAt(INSTALL_SWAT_CYCLE, { AltoKey::I, AltoKey::N, AltoKey::S, AltoKey::T, AltoKey::A, AltoKey::L, AltoKey::L, AltoKey::S, AltoKey::W,
                                   AltoKey::A, AltoKey::T, AltoKey::RETURN });
  run.typeAt(RUN_MESA_CYCLE,     { AltoKey::R, AltoKey::U, AltoKey::N, AltoKey::M, AltoKey::E, AltoKey::S, AltoKey::A, AltoKey::SPACE,
                                   AltoKey::G, AltoKey::A, AltoKey::T, AltoKey::E, AltoKey::W, AltoKey::A, AltoKey::Y, AltoKey::RETURN });
  run.runUntil(TWO_CHECKS_CYCLE);
  const std::string png        = run.writeScreen("gateway.png");
  const std::string typescript = run.typescript();
  MESSAGE("the Gateway's screen is in " << png << ", its Gate.Typescript is:\n" << typescript);
  CHECK_FALSE(run.isHalted());
  CHECK(typescript.find("in operation") != std::string::npos);
  CHECK(typescript.find("Main Memory Error") == std::string::npos);
}

TEST_SUITE_END();
