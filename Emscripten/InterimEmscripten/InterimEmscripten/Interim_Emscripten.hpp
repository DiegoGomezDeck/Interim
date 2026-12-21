#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "InputDevices_Emscripten.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "Run.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "system/AltoHardware.hpp"

#include <string>


class Interim_Emscripten {
private:
  InterimMachine_Emscripten _machine;
  InputDevices_Emscripten   _input;
  AudioOutput_Emscripten    _audioOutput;

public:
  Interim_Emscripten(const std::string& canvasID, const std::string& promFolder, const Run& run);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void start();

  void step();

  AltoHardware* machine();

  long long cycles() const;

  const DiskPackFile* pack(DiskUnit unit) const;

  void paste(const std::string& text);

};


#endif
