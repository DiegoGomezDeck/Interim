#ifndef InfoLine_hpp
#define InfoLine_hpp

#include "panels/MarkedRun.hpp"

#include <string>
#include <vector>


enum class InfoStyle {
  NAME,
  DETAILS,
  DESCRIPTION,
  HELP,
  HEADING,
  TEXT
};

class InfoLine {
private:
  InfoStyle              _style;
  std::vector<MarkedRun> _runs;

public:
  InfoLine(InfoStyle style, const std::vector<MarkedRun>& runs);

  InfoStyle style() const;

  const std::vector<MarkedRun>& runs() const;

  std::string text() const;

  bool operator==(const InfoLine& other) const;

};


#endif
