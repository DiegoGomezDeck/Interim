#ifndef PostedDisplays_Emscripten_hpp
#define PostedDisplays_Emscripten_hpp

#include "MachineDisplay.hpp"
#include "MachineDisplays.hpp"
#include "screen/AltoScreen.hpp"

#include <memory>


class PostedDisplays_Emscripten : public MachineDisplays {
public:
  std::unique_ptr<MachineDisplay> displayOf(int machine, const AltoScreen* screen) const override;

};


#endif
