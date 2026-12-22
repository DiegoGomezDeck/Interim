#ifndef CommittedFiles_hpp
#define CommittedFiles_hpp

#include "JSON.hpp"

#include <string>
#include <vector>


class CommittedFiles {
public:
  struct File {
    std::string file;
    std::string text;
    JSON        json;
  };

private:
  const std::string _folder;

public:
  explicit CommittedFiles(const std::string& folder);

  std::vector<File> all() const;

  JSON named(const std::string& file) const;

};


#endif
