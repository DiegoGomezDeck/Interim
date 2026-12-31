#include "SheetCountText.hpp"


std::string SheetCountText::of(int sheets) {
  if (sheets == 0) {
    return "No sheets yet";
  }
  return sheets == 1 ? "1 sheet" : std::to_string(sheets) + " sheets";
}

std::string SheetCountText::seeThem(int sheets) {
  return "See the " + (sheets == 1 ? "sheet" : of(sheets));
}
