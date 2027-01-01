#ifndef DeviceDrawing_hpp
#define DeviceDrawing_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/DeviceKind.hpp"
#include "room/DeviceState.hpp"
#include "room/DrawnBox.hpp"

#include <vector>


class DeviceDrawing {
private:
  PageSize              _size;
  std::vector<DrawnBox> _boxes;
  PageRect              _lamp;
  PagePoint             _soundSource;
  PageRect              _glass;

  explicit DeviceDrawing(const PageSize& size);

  static DeviceDrawing audioDAC();

  static DeviceDrawing loudspeaker();

  static DeviceDrawing dover(DeviceState state);

  static DeviceDrawing hyType();

  static DeviceDrawing diablo(DeviceState state);

  static DeviceDrawing tridentT80(DeviceState state);

  static DeviceDrawing tridentT300(DeviceState state);

  void add(const PageRect& rect, double corner, int color, double edge);

  void addOwnLamp(const PageRect& rect, double corner, int color, bool isLit);

  void addLamp(const PagePoint& centre, double radius);

  void addGlass(const PageRect& glass);

  void addKnobs(const PageRect& first, double pitch, int count, int color);

  void addButtons(const PageRect& first, double pitch);

  void addBoxOfTheSheets();

  void addBoxOfTheBlankPaper();

public:
  static constexpr double LEAST_LAMP = 6.4;

  static DeviceDrawing of(DeviceKind kind);

  static DeviceDrawing of(DeviceKind kind, DeviceState state);

  const PageSize& size() const;

  double heightFor(double width) const;

  std::vector<DrawnBox> boxesIn(const PageRect& frame) const;

  PageRect lampIn(const PageRect& frame) const;

  PageRect glassIn(const PageRect& frame) const;

  PagePoint soundSourceIn(const PageRect& frame) const;

};


#endif
