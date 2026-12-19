#include "RunCommand.hpp"


RunCommand::RunCommand(const std::string& label, const std::string& text) :
  _label(label),
  _text(text)
{
}

const std::string& RunCommand::label() const {
  return _label;
}

const std::string& RunCommand::text() const {
  return _text;
}

std::string RunCommand::typed() const {
  return _text + RETURN;
}
