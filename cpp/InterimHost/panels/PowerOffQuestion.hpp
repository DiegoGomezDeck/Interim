#ifndef PowerOffQuestion_hpp
#define PowerOffQuestion_hpp

#include <string>


class PowerOffQuestion {
public:
  static std::string question(const std::string& alto);

  static std::string warning();

  static std::string confirmation();

};


#endif
