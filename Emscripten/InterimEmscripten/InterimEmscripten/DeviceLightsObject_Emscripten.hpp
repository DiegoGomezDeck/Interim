#ifndef DeviceLightsObject_Emscripten_hpp
#define DeviceLightsObject_Emscripten_hpp

#include "room/AltoLights.hpp"
#include "room/DeviceLight.hpp"
#include "room/SoundWaves.hpp"

#include <emscripten/val.h>
#include <vector>


class DeviceLightsObject_Emscripten {
private:
  static emscripten::val wavesOf(const SoundWaves& waves);

public:
  static emscripten::val of(const std::vector<DeviceLight>& lights);

  static emscripten::val of(const AltoLights& lights);

};


#endif
