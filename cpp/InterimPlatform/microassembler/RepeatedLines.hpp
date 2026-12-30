#ifndef RepeatedLines_hpp
#define RepeatedLines_hpp

#include "microassembler/SourceLine.hpp"

#include <vector>


class RepeatedLines {
private:
  std::vector<SourceLine> _lines;
  std::vector<SourceLine> _repeated;
  int                     _copies;
  int                     _start;

  bool isRepeating() const;

  void start(const SourceLine& line);

  void finish(const SourceLine& line);

public:
  explicit RepeatedLines(const std::vector<SourceLine>& source);

  const std::vector<SourceLine>& lines() const;

};


#endif
