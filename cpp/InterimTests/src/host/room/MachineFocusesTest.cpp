#include "doctest.h"

#include "fakes/MachineFocusSpy.hpp"
#include "room/MachineFocuses.hpp"

#include <vector>


TEST_CASE("MachineFocuses tells the focus to all of its own") {
  MachineFocusSpy input;
  MachineFocusSpy sound;
  MachineFocuses  focuses(&input);
  focuses.add(&sound);
  focuses.focus(1);
  focuses.focus(0);
  CHECK(input.focuses() == sound.focuses());
  CHECK(sound.focuses() == std::vector<int>{ 1, 0 });
}
