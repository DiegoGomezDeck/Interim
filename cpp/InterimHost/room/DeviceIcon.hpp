#ifndef DeviceIcon_hpp
#define DeviceIcon_hpp

#include "panels/PagePoint.hpp"
#include "room/DeviceKind.hpp"

#include <vector>


class DeviceIcon {
private:
  static std::vector<std::vector<PagePoint>> audioDAC();

  static std::vector<std::vector<PagePoint>> loudspeaker();

  static std::vector<std::vector<PagePoint>> dover();

  static std::vector<std::vector<PagePoint>> hyType();

  static std::vector<std::vector<PagePoint>> diablo();

  static std::vector<std::vector<PagePoint>> trident();

  static std::vector<std::vector<PagePoint>> withSoundWaves(std::vector<std::vector<PagePoint>> lines);

  static std::vector<PagePoint> box(double left, double top, double right, double bottom);

  static std::vector<PagePoint> arc(const PagePoint& centre, double across, double down, double fromDegrees, double toDegrees);

  static std::vector<PagePoint> oval(const PagePoint& centre, double across, double down);

public:
  static constexpr double SIDE = 24;

  static std::vector<std::vector<PagePoint>> of(DeviceKind kind);

};


#endif
