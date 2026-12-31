#ifndef HelpPlace_hpp
#define HelpPlace_hpp

#include "panels/PageRect.hpp"
#include "room/AltoDevice.hpp"
#include "room/DeviceKind.hpp"

#include <string>


class HelpPlace {
private:
  std::string _section;
  std::string _label;
  PageRect    _button;

  HelpPlace(const std::string& section, const std::string& label, const PageRect& button);

  static HelpPlace about(const std::string& name, const std::string& section, const PageRect& button);

  static std::string sectionOf(DeviceKind kind);

  static PageRect fingerWidthAround(const PageRect& drawn, const PageRect& body);

public:
  static HelpPlace keyboardIn(const PageRect& body);

  static HelpPlace mouseIn(const PageRect& body);

  static HelpPlace firstDriveAt(const PageRect& frame);

  static HelpPlace deviceAt(const AltoDevice& device, const PageRect& frame);

  static HelpPlace ethernetAt(const PageRect& name);

  const std::string& section() const;

  const std::string& label() const;

  const PageRect& button() const;

  bool operator==(const HelpPlace& other) const;

};


#endif
