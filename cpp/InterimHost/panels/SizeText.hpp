#ifndef SizeText_hpp
#define SizeText_hpp

#include <string>


class SizeText {
public:
  static std::string larger();

  static std::string smaller();

  static std::string largerWhen(bool isTheLargest);

  static std::string smallerWhen(bool isAlone);

};


#endif
