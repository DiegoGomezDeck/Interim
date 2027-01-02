#include "HelpText_Emscripten.hpp"

#include <map>
#include <vector>

using emscripten::val;


val HelpText_Emscripten::sections(const std::string& fragment) {
  return val::array(HelpText(fragment).sections());
}

HelpText HelpText_Emscripten::whole(const std::string& fragment, const val& sections) {
  const HelpText                     text(fragment);
  std::map<std::string, std::string> contents;
  for (const std::string& name : text.sections()) {
    contents[name] = sections[name].as<std::string>();
  }
  return text.with(contents);
}

std::string HelpText_Emscripten::description(const std::string& fragment, const val& sections) {
  return whole(fragment, sections).description().html({});
}

std::string HelpText_Emscripten::html(const std::string& fragment, const val& sections, const val& labels) {
  return whole(fragment, sections).html(emscripten::vecFromJSArray<std::string>(labels));
}
