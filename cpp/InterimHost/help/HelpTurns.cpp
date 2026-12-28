#include "help/HelpTurns.hpp"

#include "help/HelpHTML.hpp"
#include "help/TextScanner.hpp"

#include <cstdlib>


const std::string HelpTurns::STEP         = "  <li data-machine=\"";
const std::string HelpTurns::SENTENCE     = "\" data-turn=\"";
const std::string HelpTurns::SENTENCE_END = "\">";
const std::string HelpTurns::STEPS        = "<ol>\n" + STEP;
const std::string HelpTurns::STEPS_END    = "</ol>";

HelpTurns::HelpTurns(const std::string& fragment, const std::vector<std::string>& labels) :
  _labels(labels),
  _before(),
  _turns(),
  _after()
{
  if (fragment.find(SENTENCE) == std::string::npos) {
    _before = fragment;
    return;
  }
  TextScanner scanner(fragment);
  _before = scanner.upTo(STEPS);
  scanner.skip(STEPS);
  TextScanner steps(scanner.through("\n" + STEPS_END) + "\n");
  while (!steps.atEnd()) {
    add(steps.through(STEP));
  }
  while (!scanner.atEnd()) {
    _after += scanner.next();
  }
}

void HelpTurns::add(const std::string& step) {
  TextScanner       scanner(step);
  const std::string machine = scanner.upTo("\"");
  if (scanner.skip(SENTENCE)) {
    _turns.push_back({ std::strtoul(machine.c_str(), nullptr, 10), scanner.upTo(SENTENCE_END), "" });
  }
  _turns.back().steps += STEP + machine;
  while (!scanner.atEnd()) {
    _turns.back().steps += scanner.next();
  }
}

int HelpTurns::size() const {
  return (int) _turns.size();
}

int HelpTurns::machineOf(int turn) const {
  return (int) _turns.at((size_t) turn).machine;
}

TurnOrder HelpTurns::order() const {
  std::vector<int> machines;
  for (int turn = 0; turn < size(); turn++) {
    machines.push_back(machineOf(turn));
  }
  return TurnOrder(machines);
}

std::string HelpTurns::titleOf(int turn) const {
  return "Turn " + std::to_string(turn + 1) + " of " + std::to_string(size());
}

std::string HelpTurns::room() const {
  if (_turns.empty()) {
    return HelpHTML(_before, _labels).text();
  }
  std::string html = withCommands(_before) + "<ol class=\"turns\">\n";
  for (int turn = 0; turn < size(); turn++) {
    html += "<li>" + buttonOf(turn, "turn", "") + " <span>" + _turns.at((size_t) turn).sentence + "</span></li>\n";
  }
  return html + STEPS_END + HelpHTML(_after, _labels).text();
}

std::string HelpTurns::stepsOf(int turn) const {
  const std::string steps = "<ol class=\"steps\">\n" + withCommands(_turns.at((size_t) turn).steps) + STEPS_END;
  return turn + 1 == size() ? steps : steps + "\n" + buttonOf(turn + 1, "turn next", "Next: ");
}

std::string HelpTurns::whole() const {
  std::string html = room();
  for (int turn = 0; turn < size(); turn++) {
    html += stepsOf(turn);
  }
  return html;
}

std::string HelpTurns::labelOf(size_t machine) const {
  return machine < _labels.size() ? HelpHTML::escaped(_labels[machine]) : "";
}

std::string HelpTurns::buttonOf(int turn, const std::string& kind, const std::string& prefix) const {
  const size_t machine = _turns.at((size_t) turn).machine;
  return "<button type=\"button\" class=\"" + kind + "\" data-turn=\"" + std::to_string(turn) + "\" data-machine=\"" + std::to_string(machine) + "\">" + prefix + labelOf(machine) + "</button>";
}

std::string HelpTurns::withCommands(const std::string& fragment) const {
  return HelpHTML(fragment, {}).text();
}
