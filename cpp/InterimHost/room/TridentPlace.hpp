#ifndef TridentPlace_hpp
#define TridentPlace_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoDevice.hpp"
#include "room/AltoFrames.hpp"
#include "room/AltoGroup.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"

#include <vector>


class TridentPlace {
private:
  static constexpr double MONITOR_WIDTH     = 310;
  static constexpr double CABINET_WIDTH     = 490;
  static constexpr double SHOWN             = 74;
  static constexpr double WIDTH             = 140;
  static constexpr double GAP               = 8;
  static constexpr double WIRE_ABOVE        = 110;
  static constexpr double WIRE              = 2;
  static constexpr double HALO              = 1;
  static constexpr double NAME_ABOVE        = 60;
  static constexpr double WIDEST_NAME       = 190;
  static constexpr double NAME_SIZE         = 10;
  static constexpr double WIDTH_OF_A_LETTER = 0.56;
  static constexpr double SIDES_OF_A_NAME   = 10;

  AltoFrames _alto;
  double     _right;
  double     _unit;

  PageRect frame() const;

  double nameWidthOf(const AltoDevice& trident) const;

public:
  explicit TridentPlace(const AltoFrames& alto);

  static PageSize sizeWithPartOf(const PageSize& alto);

  static AltoGroup beside(const PageSize& alto);

  DrawnDevice drawn(const AltoDevice& trident) const;

  std::vector<DrawnBox> boxes() const;

};


#endif
