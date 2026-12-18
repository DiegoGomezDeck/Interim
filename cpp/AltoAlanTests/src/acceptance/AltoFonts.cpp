#include "AltoFonts.hpp"

#include "acceptance/AltoAlanResources.hpp"

#include <filesystem>


std::string AltoFonts::gacha10() {
  return AltoAlanResources::folder() + "/restricted/chm/Indigo/AltoFonts/Gacha10.al!3";
}

std::string AltoFonts::gacha12VeryThin() {
  return AltoAlanResources::folder() + "/restricted/chm/Indigo/AltoFonts/VeryThin/Gacha12.al!1";
}

std::string AltoFonts::diExSysFont() {
  return AltoAlanResources::folder() + "/restricted/chm/_cd8_/alto/sysfont.al!2";
}

bool AltoFonts::present() {
  return std::filesystem::is_regular_file(gacha10()) && std::filesystem::is_regular_file(gacha12VeryThin()) && std::filesystem::is_regular_file(diExSysFont());
}
