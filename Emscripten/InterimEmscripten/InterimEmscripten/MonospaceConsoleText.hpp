#ifndef MonospaceConsoleText_hpp
#define MonospaceConsoleText_hpp

#include <string>


class MonospaceConsoleText {
public:
  static const std::string STYLE;

  static std::string format(const std::string& text);

};


#endif
