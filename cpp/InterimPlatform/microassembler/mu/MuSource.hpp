#ifndef MuSource_hpp
#define MuSource_hpp

#include "microassembler/mu/MuStatement.hpp"

#include <filesystem>
#include <string>
#include <vector>


class MuSource {
private:
  static const int MOST_NESTED_INCLUDES = 3;

  const std::filesystem::path _folder;
  std::vector<MuStatement>    _statements;

  void read(const std::filesystem::path& path, const std::string& name, int depth);

  void include(const MuStatement& statement, int depth);

public:
  explicit MuSource(const std::string& path);

  const std::vector<MuStatement>& statements() const;

};


#endif
