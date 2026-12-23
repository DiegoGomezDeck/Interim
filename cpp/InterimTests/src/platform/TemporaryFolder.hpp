#ifndef TemporaryFolder_hpp
#define TemporaryFolder_hpp

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <system_error>
#include <unistd.h>


class TemporaryFolder {
private:
  const std::filesystem::path _path;

  static std::filesystem::path newFolder() {
    std::string name = (std::filesystem::temp_directory_path() / "InterimTests-XXXXXX").string();
    if (mkdtemp(name.data()) == nullptr) {
      throw std::runtime_error("no new folder " + name);
    }
    return name;
  }

public:
  TemporaryFolder() :
    _path(newFolder())
  {
  }

  ~TemporaryFolder() {
    std::error_code ignored;
    std::filesystem::remove_all(_path, ignored);
  }

  TemporaryFolder(const TemporaryFolder&) = delete;

  TemporaryFolder& operator=(const TemporaryFolder&) = delete;

  std::string path() const {
    return _path.string();
  }

  std::string file(const std::string& name) const {
    return (_path / name).string();
  }

  std::string write(const std::string& name, const std::string& text) const {
    std::ofstream(_path / name) << text;
    return file(name);
  }

};


#endif
