#include "doctest.h"

#include "cpu/DispatchPROM.hpp"
#include "cpu/NewDispatchPROMChip.hpp"
#include "cpu/OldDispatchPROMChip.hpp"
#include "fakes/PROMImagesFake.hpp"

#include <stdexcept>


static const int          DISPATCHES    = 256;
static const int          ADDRESS_LINES = 8;
static const unsigned int ALL_ONES      = 0xFu;

static PROMImagesFake promOf(const std::string& prom, unsigned int data) {
  PROMImagesFake proms;
  proms.erase(prom, DISPATCHES);
  for (int address = 0; address < DISPATCHES; address++) {
    proms.store(prom, address, data);
  }
  return proms;
}

TEST_CASE("DispatchPROM reads ACSOURCE.NEW of zeros as dispatches of 17B: the PROM holds the complement of each dispatch, as ContrAlto loads it") {
  const NewDispatchPROMChip chip;
  const PROMImagesFake      proms = promOf("ACSOURCE.NEW", 0u);
  const DispatchPROM        dispatch(&proms, &chip);
  for (int address = 0; address < DISPATCHES; address++) {
    CHECK(dispatch.read(address) == 017);
  }
}

TEST_CASE("DispatchPROM takes ACSOURCE.NEW's data lines in reverse order, its line 0 giving the dispatch's bit of weight 10B, as ContrAlto loads it") {
  const NewDispatchPROMChip chip;
  const unsigned int        allLinesButLine0 = 016u;
  const PROMImagesFake      proms            = promOf("ACSOURCE.NEW", allLinesButLine0);
  const DispatchPROM        dispatch(&proms, &chip);
  CHECK(dispatch.read(0) == 010);
  CHECK(dispatch.read(DISPATCHES - 1) == 010);
}

TEST_CASE("DispatchPROM drives the PROM's address line 7-n from address bit n, inverted, as ContrAlto and SALTO load ACSOURCE.NEW and 2KCTL.U3") {
  const NewDispatchPROMChip chip;
  for (int bit = 0; bit < ADDRESS_LINES; bit++) {
    PROMImagesFake proms = promOf("ACSOURCE.NEW", ALL_ONES);
    proms.store("ACSOURCE.NEW", (DISPATCHES - 1) ^ (1 << (ADDRESS_LINES - 1 - bit)), 0u);
    const DispatchPROM dispatch(&proms, &chip);
    CHECK(dispatch.read(1 << bit) == 017);
    CHECK(dispatch.read(0) == 0);
  }
}

TEST_CASE("DispatchPROM reads ACSOURCE.OLD, the Alto II 2KCTL.U3 dump, with its data lines inverted and in order, as SALTO loads 2kctl.u3") {
  const OldDispatchPROMChip chip;
  const unsigned int        allLinesButLine0 = 016u;
  const PROMImagesFake      proms            = promOf("ACSOURCE.OLD", allLinesButLine0);
  const DispatchPROM        dispatch(&proms, &chip);
  CHECK(dispatch.read(0) == 1);
  CHECK(dispatch.read(DISPATCHES - 1) == 1);
}

TEST_CASE("DispatchPROM drives ACSOURCE.OLD's address lines as ACSOURCE.NEW's: address bit n drives line 7-n, inverted") {
  const OldDispatchPROMChip chip;
  const int                 bit   = 1;
  PROMImagesFake            proms = promOf("ACSOURCE.OLD", ALL_ONES);
  proms.store("ACSOURCE.OLD", (DISPATCHES - 1) ^ (1 << (ADDRESS_LINES - 1 - bit)), 0u);
  const DispatchPROM dispatch(&proms, &chip);
  CHECK(dispatch.read(1 << bit) == 017);
  CHECK(dispatch.read(0) == 0);
}

TEST_CASE("DispatchPROM refuses a PROM that does not hold 256 nibbles") {
  const NewDispatchPROMChip chip;
  PROMImagesFake            proms;
  proms.erase("ACSOURCE.NEW", DISPATCHES / 2);
  CHECK_THROWS_WITH_AS(DispatchPROM(&proms, &chip), "a dispatch PROM holds 256 nibbles", std::logic_error);
}
