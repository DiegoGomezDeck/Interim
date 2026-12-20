#ifndef MemoryErrorLogic_hpp
#define MemoryErrorLogic_hpp


class MemoryErrorLogic {
private:
  static const unsigned short ERROR_FREE_MESR = 0177777;

  unsigned short _mear;

public:
  MemoryErrorLogic();

  void reference(int address);

  unsigned short readMEAR() const;

  unsigned short readMESR() const;

};


#endif
