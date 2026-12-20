#ifndef XBUS_hpp
#define XBUS_hpp


class XBUS {
private:
  static const int            ADDRESS = 0177020;
  static const int            WORDS   = 4;
  static const unsigned short OPEN    = 0177777;

public:
  XBUS();

  static bool isXBUS(int address);

  unsigned short read() const;

};


#endif
