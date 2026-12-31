#ifndef SmalltalkScreen_hpp
#define SmalltalkScreen_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "room/DrawnBox.hpp"

#include <vector>


class SmalltalkScreen {
private:
  PagePoint             _corner;
  double                _cell;
  std::vector<DrawnBox> _boxes;

public:
  SmalltalkScreen(const PageRect& screen, double columns);

  void addWindow(const PageRect& window);

  void addLine(double x, double y, double width, double height);

  void addCursor(double x, double y, double dot);

  const std::vector<DrawnBox>& boxes() const;

};


#endif
