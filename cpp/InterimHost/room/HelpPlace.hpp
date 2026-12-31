#ifndef HelpPlace_hpp
#define HelpPlace_hpp

#include "panels/PageRect.hpp"

#include <string>


class HelpPlace {
private:
  std::string _section;
  PageRect    _button;

  HelpPlace(const std::string& section, const PageRect& button);

  static PageRect fingerWidthAround(const PageRect& drawn, const PageRect& body);

public:
  static HelpPlace keyboardIn(const PageRect& body);

  static HelpPlace mouseIn(const PageRect& body);

  const std::string& section() const;

  std::string label() const;

  const PageRect& button() const;

  bool operator==(const HelpPlace& other) const;

};


#endif
