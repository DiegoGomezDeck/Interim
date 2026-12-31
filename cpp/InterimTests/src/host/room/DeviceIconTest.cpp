#include "doctest.h"

#include "room/DeviceIcon.hpp"

#include <algorithm>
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

static double middleOf(const std::vector<std::vector<PagePoint>>& lines) {
  double left  = DeviceIcon::SIDE;
  double right = 0;
  for (const std::vector<PagePoint>& line : lines) {
    for (const PagePoint& point : line) {
      left  = std::min(left, point.x());
      right = std::max(right, point.x());
    }
  }
  return (left + right) / 2;
}

TEST_CASE("DeviceIcon draws the two sound devices silent, alone in the middle of their square: their waves show only while they sound") {
  CHECK(middleOf(DeviceIcon::of(DeviceKind::AUDIO_DAC)) == doctest::Approx(DeviceIcon::SIDE / 2));
  CHECK(middleOf(DeviceIcon::of(DeviceKind::LOUDSPEAKER)) == doctest::Approx(DeviceIcon::SIDE / 2));
}
