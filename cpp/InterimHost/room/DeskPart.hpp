#ifndef DeskPart_hpp
#define DeskPart_hpp

#include "panels/PageRect.hpp"

#include <string>


class DeskPart {
private:
  std::string _section;
  PageRect    _button;

  DeskPart(const std::string& section, const PageRect& button);

  static PageRect fingerWidthAround(const PageRect& drawn, const PageRect& body);

public:
  static DeskPart keyboardIn(const PageRect& body);

  static DeskPart mouseIn(const PageRect& body);

  const std::string& section() const;

  std::string label() const;

  const PageRect& button() const;

  bool operator==(const DeskPart& other) const;

};


#endif
