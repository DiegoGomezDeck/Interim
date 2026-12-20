#ifndef MarkedText_hpp
#define MarkedText_hpp

#include "panels/MarkedRun.hpp"

#include <string>
#include <vector>


class MarkedText {
private:
  static constexpr char BACKTICK = '`';

public:
  static std::vector<MarkedRun> runsOf(const std::string& text);

};


#endif
