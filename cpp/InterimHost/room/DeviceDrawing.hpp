#ifndef DeviceDrawing_hpp
#define DeviceDrawing_hpp

#include "panels/PageSize.hpp"
#include "room/DeviceKind.hpp"
#include "room/DrawnBox.hpp"

#include <vector>


class DeviceDrawing {
private:
  PageSize              _size;
  std::vector<DrawnBox> _boxes;

  explicit DeviceDrawing(const PageSize& size);

  static DeviceDrawing audioDAC();

  static DeviceDrawing loudspeaker();

  static DeviceDrawing dover();

  static DeviceDrawing hyType();

  static DeviceDrawing diablo();

  static DeviceDrawing tridentT80();

  static DeviceDrawing tridentT300();

  void add(const PageRect& rect, double corner, int color, double edge);

  void addKnobs(const PageRect& first, double pitch, int count, int color);

  void addButtons(const PageRect& first, double pitch);

  void addBoxOfTheSheets();

  void addBoxOfTheBlankPaper();

public:
  static DeviceDrawing of(DeviceKind kind);

  const PageSize& size() const;

  double heightFor(double width) const;

  std::vector<DrawnBox> boxesIn(const PageRect& frame) const;

};


#endif
