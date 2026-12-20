#ifndef InputDevices_hpp
#define InputDevices_hpp

#include "cpu/Mouse.hpp"
#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseMotion.hpp"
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
  MouseMotion   _mouseMotion;

protected:
  static const unsigned short UNMAPPED = 0;

  explicit InputDevices(unsigned short utilinIdle);

public:
  InputDevices();

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  Mouse* mouse();

  void keyDown(AltoKey key);

  void keyUp(AltoKey key);

  void mouseButtonDown(MouseButton button);

  void mouseButtonUp(MouseButton button);

  void keysetKeyDown(KeysetKey key);

  void keysetKeyUp(KeysetKey key);

  void mouseMoved(int dx, int dy);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
