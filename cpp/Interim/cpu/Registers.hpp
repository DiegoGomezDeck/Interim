#ifndef Registers_hpp
#define Registers_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class Registers {
private:
  static const int R_COUNT = 32;
  static const int S_BANKS = 8;
  static const int S_COUNT = S_BANKS * R_COUNT;

  unsigned short _r[R_COUNT];
  unsigned short _s[S_COUNT];
  unsigned short _t;
  unsigned short _l;
  unsigned short _m;
  unsigned short _ir;
  bool           _aluc0;
  bool           _skip;
  bool           _carry;

public:
  Registers();

  unsigned short r(int rsel) const;

  void loadR(int rsel, unsigned short word);

  unsigned short s(int bank, int rsel) const;

  void loadS(int bank, int rsel, unsigned short word);

  unsigned short t() const;

  void loadT(unsigned short word);

  unsigned short l() const;

  void loadL(unsigned short word);

  unsigned short m() const;

  void loadM(unsigned short word);

  unsigned short ir() const;

  void loadIR(unsigned short word);

  bool aluc0() const;

  void loadALUC0(bool carry);

  bool skip() const;

  void loadSKIP(bool skip);

  bool carry() const;

  void loadCARRY(bool carry);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
