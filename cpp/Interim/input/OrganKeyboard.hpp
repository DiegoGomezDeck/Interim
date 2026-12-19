#ifndef OrganKeyboard_hpp
#define OrganKeyboard_hpp


class OrganKeyboard {
private:
  static const int            ADDRESS = 0177140;
  static const int            WORDS   = 16;
  static const unsigned short IDLE    = 0176000;

public:
  OrganKeyboard();

  static bool isOrganKeyboard(int address);

  unsigned short read() const;

};


#endif
