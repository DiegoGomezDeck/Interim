#ifndef CanvasDisplays_Emscripten_hpp
#define CanvasDisplays_Emscripten_hpp

#include "MachineDisplay.hpp"
#include "MachineDisplays.hpp"
#include "screen/AltoScreen.hpp"

#include <memory>
#include <string>
#include <vector>


class CanvasDisplays_Emscripten : public MachineDisplays {
private:
  const std::vector<std::string> _canvasIDs;

public:
  explicit CanvasDisplays_Emscripten(const std::vector<std::string>& canvasIDs);

  std::unique_ptr<MachineDisplay> displayOf(int machine, const AltoScreen* screen) const override;

};


#endif
