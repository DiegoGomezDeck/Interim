#ifndef PacedInput_hpp
#define PacedInput_hpp

#include "input/AltoKey.hpp"
#include "input/BootKeys.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/InputRest.hpp"
#include "input/MouseHand.hpp"
#include "input/PastedText.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoHardware.hpp"

#include <string>
#include <vector>


class PacedInput {
private:
  BootKeys   _bootKeys;
  InputPacer _pacer;
  PastedText _pastedText;
  MouseHand  _mouseHand;
  InputRest  _rest;

  bool staysAtRest();

public:
  explicit PacedInput(InputDevices* devices);

  InputPacer* pacer();

  MouseHand* mouseHand();

  void holdToBoot(const std::vector<AltoKey>& keys);

  void mouseMoved(int dx, int dy);

  void paste(const std::string& text);

  bool isAtRest() const;

  void elapse(int cycles);

  void run(AltoHardware* machine, int cycles);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
