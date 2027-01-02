#ifndef MuText_hpp
#define MuText_hpp

#include "microassembler/mu/MuStatement.hpp"

#include <string>
#include <vector>


class MuText {
private:
  const std::string        _file;
  std::vector<MuStatement> _statements;
  std::string              _text;
  int                      _line;
  int                      _start;

  void read(char character);

  void finishStatement();

  std::string place(int line) const;

  static size_t endOfLine(const std::string& text, size_t position);

  static std::string withLineFeeds(const std::string& text);

public:
  MuText(const std::string& file, const std::string& text);

  const std::vector<MuStatement>& statements() const;

};


#endif
