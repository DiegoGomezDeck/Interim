#include "MarkedText.hpp"

#include <algorithm>


std::vector<MarkedRun> MarkedText::runsOf(const std::string& text) {
  std::vector<MarkedRun> runs;
  bool                   isCode = false;
  size_t                 start  = 0;
  while (start <= text.size()) {
    const size_t backtick = std::min(text.find(BACKTICK, start), text.size());
    if (backtick > start) {
      runs.push_back(MarkedRun(text.substr(start, backtick - start), isCode));
    }
    isCode = !isCode;
    start  = backtick + 1;
  }
  return runs;
}
