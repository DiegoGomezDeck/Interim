#include "AltoFonts.hpp"

#include "acceptance/InterimResources.hpp"

#include <filesystem>


std::string AltoFonts::gacha10() {
  return InterimResources::folder() + "/restricted/chm/Indigo/AltoFonts/Gacha10.al!3";
}

std::string AltoFonts::gacha12VeryThin() {
  return InterimResources::folder() + "/restricted/chm/Indigo/AltoFonts/VeryThin/Gacha12.al!1";
}

std::string AltoFonts::diExSysFont() {
  return InterimResources::folder() + "/restricted/chm/_cd8_/alto/sysfont.al!2";
}

std::string AltoFonts::cream10() {
  return InterimResources::folder() + "/restricted/chm/Indigo/AltoFonts/Cream10.al!2";
}

std::string AltoFonts::clarity14() {
  return InterimResources::folder() + "/restricted/chm/Indigo/AltoFonts/Clarity14.al!1";
}

std::string AltoFonts::originalHelvetica8() {
  return InterimResources::folder() + "/restricted/chm/Indigo/AltoFonts/Original/Helvetica8.al!4";
}

bool AltoFonts::present() {
  return std::filesystem::is_regular_file(gacha10()) && std::filesystem::is_regular_file(gacha12VeryThin()) && std::filesystem::is_regular_file(diExSysFont()) && std::filesystem::is_regular_file(cream10()) && std::filesystem::is_regular_file(clarity14()) && std::filesystem::is_regular_file(originalHelvetica8());
}
