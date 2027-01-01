#ifndef BootKeys_hpp
#define BootKeys_hpp

#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "input/KeyboardReadObserver.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <vector>


class BootKeys : public KeyboardReadObserver {
private:
  Keyboard* const _keyboard;
  bool            _held[Keyboard::KEY_COUNT];
  bool            _unread[Keyboard::WORDS];

  bool wereRead() const;

  void release();

public:
  explicit BootKeys(Keyboard* keyboard);

  void hold(const std::vector<AltoKey>& keys);

  bool areHeld() const;

  void releaseOnceRead();

  void keyboardWordRead(int word);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
