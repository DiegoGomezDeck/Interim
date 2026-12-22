#ifndef TemporaryFolder_hpp
#define TemporaryFolder_hpp

#include <string>


class TemporaryFolder {
private:
  std::string _path;

public:
  TemporaryFolder();

  TemporaryFolder(const TemporaryFolder&) = delete;

  TemporaryFolder& operator=(const TemporaryFolder&) = delete;

  ~TemporaryFolder();

  const std::string& path() const;

  std::string file(const std::string& name) const;

  void makeFolder(const std::string& relativePath) const;

  std::string write(const std::string& name, const std::string& bytes) const;

};


#endif
