#include "SnapshotNotes.hpp"


static const std::string BLANKS = " \t\r\n";
static const std::string BY     = "By ";

SnapshotNotes::SnapshotNotes() :
  SnapshotNotes("", "")
{
}

SnapshotNotes::SnapshotNotes(const std::string& description, const std::string& author) :
  _description(trimmed(description)),
  _author(trimmed(author))
{
}

std::string SnapshotNotes::trimmed(const std::string& text) {
  const size_t first = text.find_first_not_of(BLANKS);
  if (first == std::string::npos) {
    return "";
  }
  return text.substr(first, text.find_last_not_of(BLANKS) - first + 1);
}

const std::string& SnapshotNotes::description() const {
  return _description;
}

const std::string& SnapshotNotes::author() const {
  return _author;
}

bool SnapshotNotes::isEmpty() const {
  return _description.empty() && _author.empty();
}

std::string SnapshotNotes::text() const {
  if (_author.empty()) {
    return _description;
  }
  return _description + (_description.empty() ? "" : "\n") + BY + _author;
}
