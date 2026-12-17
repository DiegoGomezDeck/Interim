#ifndef OrganKeyboard_hpp
#define OrganKeyboard_hpp


class OrganKeyboard {
private:
  static const unsigned short IDLE = 0176000;

public:
  OrganKeyboard();

  unsigned short read() const;

};


#endif
