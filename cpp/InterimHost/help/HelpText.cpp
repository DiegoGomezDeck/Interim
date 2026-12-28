#include "help/HelpText.hpp"

#include "help/HelpHTML.hpp"
#include "help/StepsLeft.hpp"
#include "help/TextScanner.hpp"

#include <algorithm>


const std::string HelpText::INCLUDE     = " data-include=\"";
const std::string HelpText::INCLUDE_END = "\">";

HelpText::HelpText(const std::string& fragment) :
  _fragment(fragment)
{
}

std::vector<std::string> HelpText::sections() const {
  std::vector<std::string> names;
  TextScanner              scanner(_fragment);
  scanner.through(INCLUDE);
  while (!scanner.atEnd()) {
    const std::string name = scanner.through(INCLUDE_END);
    if (std::find(names.begin(), names.end(), name) == names.end()) {
      names.push_back(name);
    }
    scanner.through(INCLUDE);
  }
  return names;
}

HelpText HelpText::with(const std::map<std::string, std::string>& sections) const {
  TextScanner scanner(_fragment);
  std::string whole = scanner.upTo(INCLUDE);
  while (scanner.skip(INCLUDE)) {
    const std::string name    = scanner.through(INCLUDE_END);
    const auto        section = sections.find(name);
    whole += section == sections.end() ? INCLUDE + name + INCLUDE_END : ">" + section->second;
    whole += scanner.upTo(INCLUDE);
  }
  return HelpText(whole);
}

HelpText HelpText::startedFrom(const std::string& snapshotFile) const {
  return HelpText(StepsLeft(_fragment, snapshotFile).fragment());
}

std::string HelpText::html(const std::vector<std::string>& labels) const {
  return HelpHTML(_fragment, labels).text();
}

HelpTurns HelpText::turns(const std::vector<std::string>& labels) const {
  return HelpTurns(_fragment, labels);
}
