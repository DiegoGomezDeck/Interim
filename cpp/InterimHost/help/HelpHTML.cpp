#include "help/HelpHTML.hpp"

#include "RunCommand.hpp"
#include "SharedConversions.hpp"


const std::string HelpHTML::STEP        = "<li data-machine=\"";
const std::string HelpHTML::TITLE       = "<h3>";
const std::string HelpHTML::COMMAND     = "<code class=\"type\">";
const std::string HelpHTML::COMMAND_END = "</code>";

HelpHTML::HelpHTML(const std::string& fragment, const std::vector<std::string>& labels) :
  _labels(labels),
  _fragment(fragment),
  _machine(0),
  _isStepUntitled(false),
  _html()
{
}

std::string HelpHTML::text() {
  while (!_fragment.atEnd()) {
    addNext();
  }
  return _html;
}

void HelpHTML::addNext() {
  if (_fragment.skip(STEP)) {
    addStep();
  }
  else if (_fragment.skip(TITLE)) {
    addTitle();
  }
  else if (_fragment.skip(COMMAND)) {
    addButton();
  }
  else {
    _html += _fragment.next();
  }
}

void HelpHTML::addStep() {
  const std::string machine = _fragment.upTo("\"");
  _machine                  = SharedConversions::toIndex(std::stoi(machine));
  _isStepUntitled           = true;
  _html += STEP + machine;
}

void HelpHTML::addTitle() {
  _html += TITLE;
  if (namesItsMachine()) {
    _html += "<b class=\"machine\">" + escaped(_labels[_machine]) + "</b> ";
  }
  _isStepUntitled = false;
}

bool HelpHTML::namesItsMachine() const {
  return _isStepUntitled && _labels.size() > 1 && _machine < _labels.size();
}

void HelpHTML::addButton() {
  _html += buttonThatTypes(_fragment.through(COMMAND_END), _machine);
}

std::string HelpHTML::buttonThatTypes(const std::string& command, size_t machine) {
  const std::string typed = replaced(replaced(RunCommand("", command).typed(), '"', "&quot;"), '\r', "&#13;");
  return "<button type=\"button\" class=\"type\" data-machine=\"" + std::to_string(machine) + "\" data-typed=\"" + typed + "\">Type <code>" + command + COMMAND_END + "</button>";
}

std::string HelpHTML::escaped(const std::string& plain) {
  return replaced(replaced(plain, '&', "&amp;"), '<', "&lt;");
}

std::string HelpHTML::replaced(const std::string& text, char character, const std::string& entity) {
  std::string result;
  for (size_t index = 0; index < text.size(); index++) {
    const char each = text[index];
    if (each == character) {
      result += entity;
    }
    else {
      result += each;
    }
  }
  return result;
}
