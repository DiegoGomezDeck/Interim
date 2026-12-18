#ifndef PacedInput_hpp
#define PacedInput_hpp

#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/PastedText.hpp"

#include <string>


class PacedInput {
private:
  InputPacer _pacer;
  PastedText _pastedText;

public:
  explicit PacedInput(InputDevices* devices);

  InputPacer* pacer();

  void paste(const std::string& text);

  void elapse(int cycles);

};


#endif
