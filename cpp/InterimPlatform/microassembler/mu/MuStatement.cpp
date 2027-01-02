#include "MuStatement.hpp"


MuStatement::MuStatement(const std::string& place, const std::string& text) :
  _place(place),
  _text(text)
{
}

const std::string& MuStatement::place() const {
  return _place;
}

const std::string& MuStatement::text() const {
  return _text;
}
