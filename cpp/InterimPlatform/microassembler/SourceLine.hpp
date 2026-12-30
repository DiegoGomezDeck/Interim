#ifndef SourceLine_hpp
#define SourceLine_hpp

#include <string>


class SourceLine {
private:
  const int         _number;
  const std::string _text;

public:
  SourceLine(int number, const std::string& text);

  int number() const;

  const std::string& text() const;

  bool isEmpty() const;

  SourceLine replacing(const std::string& mark, const std::string& replacement) const;

};


#endif
