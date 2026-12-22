#ifndef ProgramLine_hpp
#define ProgramLine_hpp

#include <string>


class ProgramLine {
private:
  static const std::string GOT;

  const std::string _text;

public:
  explicit ProgramLine(const std::string& text);

  bool isCheck() const;

  bool passed() const;

  std::string name() const;

  std::string got() const;

};


#endif
