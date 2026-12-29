#include "DeviceIcon.hpp"

#include "SharedConversions.hpp"

#include <cmath>


static const double STEP_DEGREES = 15;
static const double RADIANS      = std::acos(-1.0) / 180;

std::vector<std::vector<PagePoint>> DeviceIcon::of(DeviceKind kind) {
  switch (kind) {
    case DeviceKind::AUDIO_DAC:
      return audioDAC();
    case DeviceKind::LOUDSPEAKER:
      return loudspeaker();
    case DeviceKind::DOVER:
      return dover();
    case DeviceKind::HYTYPE:
      return hyType();
    case DeviceKind::SECOND_DIABLO:
      return diablo();
    case DeviceKind::TRIDENT_T80:
    case DeviceKind::TRIDENT_T300:
      return trident();
  }
  return {};
}

std::vector<std::vector<PagePoint>> DeviceIcon::audioDAC() {
  return withSoundWaves({
    { PagePoint(2, 17), PagePoint(4.5, 17), PagePoint(4.5, 12), PagePoint(7.2, 12), PagePoint(7.2, 6), PagePoint(10.5, 6), PagePoint(10.5, 11), PagePoint(12.8, 11), PagePoint(12.8, 17), PagePoint(15, 17) }
  });
}

std::vector<std::vector<PagePoint>> DeviceIcon::loudspeaker() {
  return withSoundWaves({
    box(3, 3, 14.5, 21),
    oval(PagePoint(8.75, 14.5), 3.6, 3.6),
    oval(PagePoint(8.75, 6.8), 1.4, 1.4)
  });
}

std::vector<std::vector<PagePoint>> DeviceIcon::dover() {
  return {
    box(2.5, 10, 21.5, 21),
    { PagePoint(2.5, 14), PagePoint(21.5, 14) },
    { PagePoint(6, 17.5), PagePoint(11, 17.5) },
    { PagePoint(12.5, 10), PagePoint(12.5, 3), PagePoint(19, 3), PagePoint(19, 10) },
    { PagePoint(14.5, 5.8), PagePoint(17, 5.8) }
  };
}

std::vector<std::vector<PagePoint>> DeviceIcon::hyType() {
  return {
    { PagePoint(7, 11), PagePoint(7, 3), PagePoint(17, 3), PagePoint(17, 11) },
    { PagePoint(9.5, 5.5), PagePoint(14.5, 5.5) },
    { PagePoint(9.5, 8), PagePoint(14.5, 8) },
    { PagePoint(1.5, 11), PagePoint(22.5, 11) },
    { PagePoint(4, 11), PagePoint(2.5, 20), PagePoint(21.5, 20), PagePoint(20, 11) },
    oval(PagePoint(12, 15.5), 1.8, 1.8)
  };
}

std::vector<std::vector<PagePoint>> DeviceIcon::diablo() {
  return {
    box(2.5, 11, 21.5, 20),
    { PagePoint(5, 11), PagePoint(5, 8), PagePoint(19, 8), PagePoint(19, 11) },
    arc(PagePoint(12, 8), 3, 3.5, 180, 360),
    { PagePoint(5.5, 15.5), PagePoint(13, 15.5) },
    { PagePoint(17, 15.5), PagePoint(18.5, 15.5) }
  };
}

std::vector<std::vector<PagePoint>> DeviceIcon::trident() {
  return {
    { PagePoint(5, 6), PagePoint(5, 21), PagePoint(19, 21), PagePoint(19, 6) },
    oval(PagePoint(12, 6), 7, 3),
    oval(PagePoint(12, 6), 2, 0.8),
    { PagePoint(8, 17), PagePoint(16, 17) }
  };
}

std::vector<std::vector<PagePoint>> DeviceIcon::withSoundWaves(std::vector<std::vector<PagePoint>> lines) {
  lines.push_back(arc(PagePoint(15.5, 12), 3.6, 3.6, -50, 50));
  lines.push_back(arc(PagePoint(15.5, 12), 7, 7, -50, 50));
  return lines;
}

std::vector<PagePoint> DeviceIcon::box(double left, double top, double right, double bottom) {
  return { PagePoint(left, top), PagePoint(right, top), PagePoint(right, bottom), PagePoint(left, bottom), PagePoint(left, top) };
}

std::vector<PagePoint> DeviceIcon::arc(const PagePoint& centre, double across, double down, double fromDegrees, double toDegrees) {
  const int steps = SharedConversions::truncated(std::ceil((toDegrees - fromDegrees) / STEP_DEGREES));
  std::vector<PagePoint>  line;
  for (int step = 0; step <= steps; step++) {
    const double angle = (fromDegrees + step * (toDegrees - fromDegrees) / steps) * RADIANS;
    line.push_back(PagePoint(centre.x() + across * std::cos(angle), centre.y() + down * std::sin(angle)));
  }
  return line;
}

std::vector<PagePoint> DeviceIcon::oval(const PagePoint& centre, double across, double down) {
  return arc(centre, across, down, 0, 360);
}
