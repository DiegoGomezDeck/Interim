#include "doctest.h"

#include "room/DeviceIcon.hpp"

#include <vector>


static const std::vector<DeviceKind> KINDS({ DeviceKind::AUDIO_DAC, DeviceKind::LOUDSPEAKER, DeviceKind::DOVER, DeviceKind::HYTYPE, DeviceKind::SECOND_DIABLO, DeviceKind::TRIDENT_T80 });

TEST_CASE("DeviceIcon draws each kind of device its own way, with lines that stay in its square") {
  for (size_t kind = 0; kind < KINDS.size(); kind++) {
    const std::vector<std::vector<PagePoint>> lines = DeviceIcon::of(KINDS[kind]);
    CHECK_FALSE(lines.empty());
    for (const std::vector<PagePoint>& line : lines) {
      CHECK(line.size() > 1);
      for (const PagePoint& point : line) {
        CHECK(point.x() >= 1);
        CHECK(point.y() >= 1);
        CHECK(point.x() <= DeviceIcon::SIDE - 1);
        CHECK(point.y() <= DeviceIcon::SIDE - 1);
      }
    }
    for (size_t other = 0; other < kind; other++) {
      CHECK_FALSE(lines == DeviceIcon::of(KINDS[other]));
    }
  }
}

TEST_CASE("DeviceIcon draws the same sound waves beside the two sound devices") {
  const std::vector<std::vector<PagePoint>> converter   = DeviceIcon::of(DeviceKind::AUDIO_DAC);
  const std::vector<std::vector<PagePoint>> loudspeaker = DeviceIcon::of(DeviceKind::LOUDSPEAKER);
  CHECK(converter[converter.size() - 1] == loudspeaker[loudspeaker.size() - 1]);
  CHECK(converter[converter.size() - 2] == loudspeaker[loudspeaker.size() - 2]);
}
