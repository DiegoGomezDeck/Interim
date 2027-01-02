#include "MuSource.hpp"

#include "microassembler/MicrocodeError.hpp"
#include "microassembler/MicrocodeFile.hpp"
#include "microassembler/mu/MuText.hpp"


static const char INCLUDE = '#';

MuSource::MuSource(const std::string& path) :
  _folder(std::filesystem::path(path).parent_path()),
  _statements()
{
  read(path, "", 0);
}

const std::vector<MuStatement>& MuSource::statements() const {
  return _statements;
}

void MuSource::read(const std::filesystem::path& path, const std::string& name, int depth) {
  const MuText text(name, MicrocodeFile::read(path.string()));
  for (const MuStatement& statement : text.statements()) {
    if (statement.text()[0] == INCLUDE) {
      include(statement, depth + 1);
    } else {
      _statements.push_back(statement);
    }
  }
}

void MuSource::include(const MuStatement& statement, int depth) {
  const std::string           name = statement.text().substr(1);
  const std::filesystem::path path = _folder / name;
  if (depth > MOST_NESTED_INCLUDES) {
    throw MicrocodeError(statement.place(), "an include inside three others");
  }
  if (!std::filesystem::is_regular_file(path)) {
    throw MicrocodeError(statement.place(), "no microcode source " + path.string());
  }
  read(path, name, depth);
}
