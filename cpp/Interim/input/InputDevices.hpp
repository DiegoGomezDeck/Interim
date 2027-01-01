#ifndef InputDevices_hpp
#define InputDevices_hpp

#include "input/AIMMouse.hpp"
#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/OrganKeyboard.hpp"
#include "input/UTILIN.hpp"
#include "input/XBUS.hpp"
#include "memory/IOArea.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class InputDevices : public IOArea {
private:
  Keyboard      _keyboard;
  UTILIN        _utilin;
  XBUS          _xbus;
  OrganKeyboard _organKeyboard;
  AIMMouse      _mouse;

protected:
  static const unsigned short UNMAPPED = 0;

  explicit InputDevices(unsigned short utilinIdle);

public:
  InputDevices();

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  Keyboard* keyboard();

  AIMMouse* mouse();

  void keyDown(AltoKey key);

  void keyUp(AltoKey key);

  void mouseButtonDown(MouseButton button);

  void mouseButtonUp(MouseButton button);

  void keysetKeyDown(KeysetKey key);

  void keysetKeyUp(KeysetKey key);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
