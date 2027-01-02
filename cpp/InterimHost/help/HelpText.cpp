#include "help/HelpText.hpp"

#include "help/HelpHTML.hpp"
#include "help/StepsLeft.hpp"
#include "help/TextScanner.hpp"


const std::string HelpText::INCLUDE         = " data-include=\"";
const std::string HelpText::INCLUDE_END     = "\">";
const std::string HelpText::DESCRIPTION     = "<section class=\"description\">\n";
const std::string HelpText::DESCRIPTION_END = "</section>\n";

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
    if (!has(names, name)) {
      names.push_back(name);
    }
    scanner.through(INCLUDE);
  }
  return names;
}

bool HelpText::has(const std::vector<std::string>& names, const std::string& name) {
  for (const std::string& each : names) {
    if (each == name) {
      return true;
    }
  }
  return false;
}

HelpText HelpText::with(const std::map<std::string, std::string>& sections) const {
  TextScanner scanner(_fragment);
  std::string whole = scanner.upTo(INCLUDE);
  while (scanner.skip(INCLUDE)) {
    const std::string name = scanner.through(INCLUDE_END);
    whole += sections.count(name) == 0 ? INCLUDE + name + INCLUDE_END : ">" + sections.at(name);
    whole += scanner.upTo(INCLUDE);
  }
  return HelpText(whole);
}

HelpText HelpText::description() const {
  TextScanner scanner(_fragment);
  return HelpText(scanner.skip(DESCRIPTION) ? scanner.upTo(DESCRIPTION_END) : "");
}

HelpText HelpText::withoutDescription() const {
  const bool   isDescribed = TextScanner(_fragment).skip(DESCRIPTION);
  const size_t help        = isDescribed ? _fragment.find(DESCRIPTION_END) + DESCRIPTION_END.size() : 0;
  return HelpText(_fragment.substr(help));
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
