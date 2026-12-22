#ifndef TextScanner_hpp
#define TextScanner_hpp

#include <string>


class TextScanner {
private:
  const std::string _text;
  size_t            _position;

public:
  explicit TextScanner(const std::string& text);

  bool atEnd() const;

  bool skip(const std::string& expected);

  std::string upTo(const std::string& mark);

  std::string through(const std::string& mark);

  std::string next();

};


#endif
