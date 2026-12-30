#ifndef AltoDrawing_hpp
#define AltoDrawing_hpp

#include "panels/PageSize.hpp"
#include "room/AltoFrames.hpp"
#include "room/AltoPage.hpp"
#include "room/AltoPortrait.hpp"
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

  static AltoDrawing whole(const PageSize& alto, bool hasSecondDrive);

  static AltoFrames framesOf(const PageSize& alto, double left, const PageRect& base, const PageRect& side, double height);

  static PageRect scaled(const PageRect& rect, double scale);

  static PageRect placed(const PageRect& rect, const PageRect& body, double zoom);

  bool isEmpty() const;

  void add(const PageRect& rect, double corner, int color, double edge);

  void addCabinet(bool hasSecondDrive);

  void addWheel(const PageRect& wheel);

  void addDrive(const PageRect& front);

  void addVents(double top);

  static PageRect keyboardAt(double left);

  void addShadowOfTheKeyboard(double left);

  void addDesk(double left);

  void addBaseOfTheMonitor(double left);

  void addKeys(double left);

  void addMouse(double left);

  void addMonitor(double left);

public:
  static AltoDrawing of(AltoPortrait portrait, const PageSize& alto, bool hasSecondDrive);

  static double unitOf(const AltoFrames& alto);

  static PageRect secondDriveIn(const PageRect& cabinet);

  PageSize size() const;

  ScreenPlacement drawnIn(const AltoPage& page, const ScreenPlacement& bodies) const;

  std::vector<DrawnBox> boxesIn(const PageRect& body) const;

};


#endif
