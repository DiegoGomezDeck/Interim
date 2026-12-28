#include "help/MoreCommands.hpp"

#include "help/HelpHTML.hpp"
#include "help/TextScanner.hpp"


MoreCommands::MoreCommands(const std::vector<RunCommand>& commands, size_t machine) :
  _commands(commands),
  _machine(machine)
{
}

std::string MoreCommands::missingIn(const std::string& html) const {
  std::string items;
  for (const RunCommand& command : _commands) {
    if (!isIn(html, command)) {
      items += "<li><span>" + HelpHTML::escaped(command.label()) + "</span> " + buttonOf(command) + "</li>\n";
    }
  }
  return items.empty() ? "" : "<h3>More commands</h3>\n<ul class=\"moreCommands\">\n" + items + "</ul>";
}

std::string MoreCommands::buttonOf(const RunCommand& command) const {
  return HelpHTML::buttonThatTypes(HelpHTML::escaped(command.text()), _machine);
}

bool MoreCommands::isIn(const std::string& html, const RunCommand& command) const {
  const std::string text = withAngleBrackets(html);
  return text.find(withAngleBrackets(buttonOf(command))) != std::string::npos || text.find(withAngleBrackets(skippedCodeOf(command))) != std::string::npos;
}

std::string MoreCommands::skippedCodeOf(const RunCommand& command) {
  return "<code class=\"skipped\">" + HelpHTML::escaped(command.text()) + "</code>";
}

std::string MoreCommands::withAngleBrackets(const std::string& html) {
  static const std::string ENTITY = "&gt;";
  TextScanner              scanner(html);
  std::string              text = scanner.upTo(ENTITY);
  while (scanner.skip(ENTITY)) {
    text += ">" + scanner.upTo(ENTITY);
  }
  return text;
}
