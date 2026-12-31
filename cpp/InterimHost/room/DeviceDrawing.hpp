#ifndef DeviceDrawing_hpp
#define DeviceDrawing_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/DeviceKind.hpp"
#include "room/DrawnBox.hpp"

#include <vector>


class DeviceDrawing {
private:
  PageSize              _size;
  std::vector<DrawnBox> _boxes;
  PageRect              _lamp;
  PagePoint             _soundSource;

  explicit DeviceDrawing(const PageSize& size);

  static DeviceDrawing audioDAC();

  static DeviceDrawing loudspeaker();

  static DeviceDrawing dover();

  static DeviceDrawing hyType();

  static DeviceDrawing diablo();

  static DeviceDrawing tridentT80();

  static DeviceDrawing tridentT300();

  void add(const PageRect& rect, double corner, int color, double edge);

  void addLamp(const PagePoint& centre, double radius);

  void addKnobs(const PageRect& first, double pitch, int count, int color);

  void addButtons(const PageRect& first, double pitch);

  void addBoxOfTheSheets();

  void addBoxOfTheBlankPaper();

public:
  static constexpr double LEAST_LAMP = 6.4;

  static DeviceDrawing of(DeviceKind kind);

  const PageSize& size() const;

  double heightFor(double width) const;

  std::vector<DrawnBox> boxesIn(const PageRect& frame) const;

  PageRect lampIn(const PageRect& frame) const;

  PagePoint soundSourceIn(const PageRect& frame) const;

};


#endif
