#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "demos/CommittedMicrocode.hpp"
#include "files/PROMImageFiles.hpp"
#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>


static const int       ROWS                = 128;
static const int       LOW_HALF_UNIT       = 1 << 1;
static const int       HIGH_HALF_UNIT      = 1 << 8;
static const long long RETENTION           = 2 * AltoTiming::NANOSECONDS_PER_MILLI;
static const long long MOST_TICKS_OF_A_ROW = RETENTION / AltoTiming::SCANLINE_NANOSECONDS;
static const int       TICKS               = 512;
static const int       LEAST_WRAPS         = 2;

struct Refresh {
  long long cycle;
  int       address;
};

class RefreshSpyMemory : public XMMainMemory {
private:
  std::vector<int>* const _addresses;

public:
  RefreshSpyMemory(IOArea* ioArea, std::vector<int>* addresses) :
    XMMainMemory(ioArea),
    _addresses(addresses)
  {
  }

  RefreshSpyMemory(const RefreshSpyMemory&) = delete;

  RefreshSpyMemory& operator=(const RefreshSpyMemory&) = delete;

  void reference(int address, Task task, bool extended, bool refresh) override {
    if (refresh) {
      _addresses->push_back(address);
    }
    XMMainMemory::reference(address, task, extended, refresh);
  }
};

class RefreshSpySystem : public AltoIIXMSystem {
private:
  std::vector<int>* const _addresses;

public:
  explicit RefreshSpySystem(std::vector<int>* addresses) :
    _addresses(addresses)
  {
  }

  RefreshSpySystem(const RefreshSpySystem&) = delete;

  RefreshSpySystem& operator=(const RefreshSpySystem&) = delete;

  MainMemory* newMainMemory(IOArea* ioArea) const override {
    return new RefreshSpyMemory(ioArea, _addresses);
  }
};

static std::vector<Refresh> refreshesOf(const std::string& microcode) {
  std::vector<int>           addresses;
  std::vector<Refresh>       refreshes;
  const RefreshSpySystem     system(&addresses);
  const OneKRAMConfiguration oneKRAM;
  const PROMImageFiles       proms(CommittedMicrocode::romFolder(microcode));
  Alto                       alto(&proms, &system, &oneKRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none());
  while (alto.cycles() < TICKS * AltoTiming::MRT_WAKEUP_CYCLES) {
    alto.cycle();
    for (const int address : addresses) {
      refreshes.push_back({alto.cycles(), address});
    }
    addresses.clear();
  }
  return refreshes;
}

static int wrapsOf(const std::vector<Refresh>& refreshes) {
  int wraps = 0;
  for (std::size_t next = 1; next < refreshes.size(); next++) {
    wraps += refreshes[next].address < refreshes[next - 1].address ? 1 : 0;
  }
  return wraps;
}

static long long longestTicksWithoutRefresh(const std::vector<Refresh>& refreshes, int rowUnit) {
  std::vector<long long> refreshedAt((std::size_t) ROWS, refreshes.front().cycle);
  long long              longest = 0;
  for (const Refresh& refresh : refreshes) {
    long long& last = refreshedAt[(std::size_t) (refresh.address / rowUnit % ROWS)];
    longest         = std::max(longest, refresh.cycle - last);
    last            = refresh.cycle;
  }
  const long long end    = TICKS * AltoTiming::MRT_WAKEUP_CYCLES;
  const long long oldest = *std::min_element(refreshedAt.begin(), refreshedAt.end());
  longest                = std::max(longest, end - oldest);
  return (longest + AltoTiming::MRT_WAKEUP_CYCLES - 1) / AltoTiming::MRT_WAKEUP_CYCLES;
}

TEST_CASE("The microcode of our own refreshes each of the 128 rows within 2 milliseconds, be the row bits 8-14 or bits 1-7 of the address, also when the address wraps") {
  for (const std::string microcode : { "pi", "sieve" }) {
    CAPTURE(microcode);
    const std::vector<Refresh> refreshes = refreshesOf(microcode);
    REQUIRE(!refreshes.empty());
    CHECK(wrapsOf(refreshes) >= LEAST_WRAPS);
    CHECK(longestTicksWithoutRefresh(refreshes, LOW_HALF_UNIT) <= MOST_TICKS_OF_A_ROW);
    CHECK(longestTicksWithoutRefresh(refreshes, HIGH_HALF_UNIT) <= MOST_TICKS_OF_A_ROW);
  }
}
