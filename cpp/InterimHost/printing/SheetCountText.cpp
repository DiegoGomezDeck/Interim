#include "SheetCountText.hpp"


std::string SheetCountText::of(int sheets) {
  if (sheets == 0) {
    return "No sheets yet";
  }
  return sheets == 1 ? "1 sheet" : std::to_string(sheets) + " sheets";
}
