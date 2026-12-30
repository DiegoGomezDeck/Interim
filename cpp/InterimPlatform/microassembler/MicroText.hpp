#ifndef MicroText_hpp
#define MicroText_hpp

#include <string>
#include <vector>


class MicroText {
public:
  static std::string trimmed(const std::string& text);

  static std::vector<std::string> split(const std::string& text, const std::string& separator);

  static std::vector<std::string> words(const std::string& text);

  static bool isName(const std::string& text);

};


#endif
