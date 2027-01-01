#ifndef HelpPlace_hpp
#define HelpPlace_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"
#include "room/DeviceKind.hpp"
#include "room/DrawnDevice.hpp"

#include <string>


class HelpPlace {
private:
  std::string _section;
  std::string _label;
  PageRect    _button;
  int         _printsFor;

  HelpPlace(const std::string& section, const std::string& label, const PageRect& button, int printsFor);

  static HelpPlace about(const std::string& name, const std::string& section, const PageRect& button, int printsFor);

  static bool isAPrinter(DeviceKind kind);

  static std::string sectionOf(DeviceKind kind);

  static PageRect fingerWidthAround(const PageRect& drawn, const PageRect& body);

public:
  static constexpr int NO_ALTO = -1;

  static HelpPlace keyboardIn(const PageRect& body);

  static HelpPlace mouseIn(const PageRect& body);

  static HelpPlace firstDriveAt(const PageRect& frame);

  static HelpPlace driveUnderTheDesk(const DrawnDevice& drive, const PageRect& body);

  static HelpPlace deviceAt(const AltoDevice& device, int machine, const PageRect& frame);

  static HelpPlace ethernetAt(const PageRect& name);

  const std::string& section() const;

  const std::string& label() const;

  const PageRect& button() const;

  int printsFor() const;

  bool operator==(const HelpPlace& other) const;

};


#endif
