#ifndef RunCatalogue_hpp
#define RunCatalogue_hpp

#include "Run.hpp"
#include "RunFolder.hpp"

#include <string>
#include <vector>


class RunCatalogue {
private:
  static const std::string RUN_FILE_SUFFIX;
  static const std::string LAUNCHER_INDEX;

  std::vector<Run>         _runs;
  std::vector<std::string> _problems;

  static bool isRunFile(const std::string& fileName);

  void addAll(const RunFolder* folder, const std::vector<std::string>& fileNames);

  void add(const RunFolder* folder, const std::string& fileName);

  int indexOfFile(const std::string& file) const;

public:
  explicit RunCatalogue(const RunFolder* folder);

  static std::vector<std::string> catalogueFiles(const RunFolder* folder);

  int size() const;

  const Run& run(int index) const;

  bool hasFile(const std::string& file) const;

  const Run& runOfFile(const std::string& file) const;

  const std::vector<std::string>& problems() const;

};


#endif
