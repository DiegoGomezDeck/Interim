#ifndef ActivityText_hpp
#define ActivityText_hpp

#include "AltoIIActivity.hpp"
#include "InfoLine.hpp"

#include <string>
#include <vector>


class ActivityText {
private:
  static InfoLine plain(InfoStyle style, const std::string& text);

public:
  static std::vector<InfoLine> of(const AltoIIActivity& activity, bool halted);

};


#endif
