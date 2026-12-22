#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "CanvasDisplays_Emscripten.hpp"
#include "InputDevices_Emscripten.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "Room.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "room/FocusableMachine.hpp"
#include "room/MachineTurns.hpp"
#include "room/RoomFocus.hpp"
#include "system/AltoHardware.hpp"

#include <memory>
#include <string>
#include <vector>


class Interim_Emscripten {
private:
  const CanvasDisplays_Emscripten                               _displays;
  const std::vector<std::unique_ptr<InterimMachine_Emscripten>> _machines;
  AudioOutput_Emscripten                                        _audioOutput;
  RoomFocus                                                     _focus;
  InputDevices_Emscripten                                       _input;
  MachineTurns                                                  _turns;

  static std::vector<std::unique_ptr<InterimMachine_Emscripten>> machinesOf(const MachineDisplays* displays, const std::string& promFolder, const Room& room);

  std::vector<FocusableMachine*> focusableMachines() const;

  std::vector<SteppedMachine*> steppedMachines() const;

public:
  Interim_Emscripten(const std::string& inputID, const std::vector<std::string>& canvasIDs, const std::string& promFolder, const Room& room);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void start();

  void step();

  AltoHardware* machine(int index);

  long long cycles(int machine) const;

  const DiskPackFile* pack(int machine, DiskUnit unit) const;

  void mouseButtonDown(int button);

  void mouseButtonUp(int button);

  void paste(const std::string& text);

  std::vector<unsigned char> printedPagesPDF(int machine) const;

  int size() const;

  RoomFocus* focus();

};


#endif
