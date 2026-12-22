#include "TemporaryFolder.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>


TemporaryFolder::TemporaryFolder() {
  const char* const folder  = std::getenv("TMPDIR");
  const std::string pattern = std::string(folder == nullptr ? "/tmp" : folder) + "/interim-XXXXXX";
  std::vector<char> name(pattern.begin(), pattern.end());
  name.push_back('\0');
  if (mkdtemp(name.data()) == nullptr) {
    throw std::runtime_error("cannot make a folder like " + pattern);
  }
  _path = name.data();
}

TemporaryFolder::~TemporaryFolder() {
  std::error_code ignored;
  std::filesystem::remove_all(_path, ignored);
}

const std::string& TemporaryFolder::path() const {
  return _path;
}

std::string TemporaryFolder::file(const std::string& name) const {
  return _path + "/" + name;
}

void TemporaryFolder::makeFolder(const std::string& relativePath) const {
  std::filesystem::create_directories(file(relativePath));
}

std::string TemporaryFolder::write(const std::string& name, const std::string& bytes) const {
  std::ofstream(file(name), std::ios::binary) << bytes;
  return file(name);
}
