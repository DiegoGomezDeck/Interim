#ifndef AltoDrawing_hpp
#define AltoDrawing_hpp

#include "panels/PageSize.hpp"
#include "room/AltoFrames.hpp"
#include "room/AltoPage.hpp"
#include "room/AltoPortrait.hpp"
#include "room/DeviceState.hpp"
#include "room/DrawnBox.hpp"
#include "room/ScreenPlacement.hpp"

#include <vector>


class AltoDrawing {
private:
  AltoFrames            _frames;
  double                _unit;
  std::vector<DrawnBox> _boxes;

  AltoDrawing(const AltoFrames& frames, double unit);

  static AltoDrawing withKeyboard(const PageSize& alto);

  static AltoDrawing whole(const PageSize& alto, bool hasSecondDrive, DeviceState firstDrive);

  static AltoFrames framesOf(const PageSize& alto, const PageRect& base, const PageRect& side, double height);

  static PageRect scaled(const PageRect& rect, double scale);

  static PageRect placed(const PageRect& rect, const PageRect& body, double zoom);

  static PageRect driveIn(const PageRect& cabinet, const PageRect& drive);

  bool isEmpty() const;

  void add(const PageRect& rect, double corner, int color, double edge);

  void addWithItsShadow(const PageRect& rect, double corner);

  void addTop();

  void addCabinet(bool hasSecondDrive, DeviceState firstDrive);

  void addWheel(const PageRect& wheel);

  void addDrive(const PageRect& front, DeviceState state);

  void addVents(double top);

  void addDesk();

  void addBaseOfTheMonitor();

  void addKeys();

  void addMouse();

public:
  static AltoDrawing of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive);

  static AltoDrawing of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive, DeviceState firstDrive);

  static double unitOf(const AltoFrames& alto);

  static PageRect firstDriveIn(const PageRect& cabinet, bool hasSecondDrive);

  static PageRect secondDriveIn(const PageRect& cabinet);

  static PageRect keyboardIn(const PageRect& body);

  static PageRect mouseIn(const PageRect& body);

  PageSize size() const;

  double unitIn(const PageRect& body) const;

  PageRect screenIn(const PageRect& body) const;

  ScreenPlacement drawnIn(const AltoPage& page, const ScreenPlacement& bodies) const;

  std::vector<DrawnBox> boxesIn(const PageRect& body) const;

};


#endif
