#ifndef HostAddress_hpp
#define HostAddress_hpp

#include <string>


class HostAddress {
private:
  static const std::string OCTAL_DIGITS;
  static const std::string FIRST_TEXT;
  static const std::string LAST_TEXT;
  static const int         DIGITS;
  static const int         RADIX;

public:
  static const int FIRST;
  static const int LAST;

  static bool isHostAddress(const std::string& text);

  static int of(const std::string& text);

  static std::string textOf(int address);

  static std::string complaintAbout(const std::string& said);

};


#endif
