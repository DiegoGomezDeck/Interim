#ifndef Glob_hpp
#define Glob_hpp

#include <string>


class Glob {
private:
  const std::string _pattern;

  static bool matches(const std::string& pattern, size_t patternAt, const std::string& text, size_t textAt);

public:
  explicit Glob(const std::string& pattern);

  bool matches(const std::string& url) const;

};


#endif
