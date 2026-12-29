#ifndef DeviceIcon_hpp
#define DeviceIcon_hpp

#include "panels/PagePoint.hpp"
#include "room/DeviceKind.hpp"

#include <vector>


using IconLine = std::vector<PagePoint>;

class DeviceIcon {
private:
  static std::vector<IconLine> audioDAC();

  static std::vector<IconLine> loudspeaker();

  static std::vector<IconLine> dover();

  static std::vector<IconLine> hyType();

  static std::vector<IconLine> diablo();

  static std::vector<IconLine> trident();

  static std::vector<IconLine> withSoundWaves(std::vector<IconLine> lines);

  static IconLine box(double left, double top, double right, double bottom);

  static IconLine arc(const PagePoint& centre, double across, double down, double fromDegrees, double toDegrees);

  static IconLine oval(const PagePoint& centre, double across, double down);

public:
  static constexpr double SIDE = 24;

  static std::vector<IconLine> of(DeviceKind kind);

};


#endif
