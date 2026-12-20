#ifndef UTILIN_hpp
#define UTILIN_hpp

#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class UTILIN {
private:
  static const int            ADDRESS          = 0177030;
  static const int            WORDS            = 4;
  static const int            FIRST_KEYSET_BIT = 8;
  static const int            FIRST_BUTTON_BIT = 13;
  static const unsigned short IDLE             = 0175777;

  const unsigned short _idle;
  unsigned short       _depressed;

  static unsigned short maskOf(int bit);

  void depress(int bit);

  void raise(int bit);

public:
  static const unsigned short ALTO_I_IDLE = 0177777;

  UTILIN();

  explicit UTILIN(unsigned short idle);

  static bool isUTILIN(int address);

  unsigned short read() const;

  void pressButton(MouseButton button);

  void releaseButton(MouseButton button);

  void pressKeysetKey(KeysetKey key);

  void releaseKeysetKey(KeysetKey key);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
