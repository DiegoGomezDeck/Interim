#ifndef RunCatalogue_hpp
#define RunCatalogue_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "RunFolder.hpp"

#include <string>
#include <vector>


class RunCatalogue {
private:
  static const std::string RUN_FILE_SUFFIX;
  static const std::string LAUNCHER_INDEX;

  std::vector<Run>         _runs;
  std::vector<Room>        _rooms;
  std::vector<std::string> _problems;

  static Room roomOf(const Run& run, const std::string& text);

  static bool isRunFile(const std::string& fileName);

  void addAll(const RunFolder* folder, const std::vector<std::string>& fileNames);

  void add(const RunFolder* folder, const std::string& fileName);

public:
  explicit RunCatalogue(const RunFolder* folder);

  static std::vector<std::string> catalogueFiles(const RunFolder* folder);

  int size() const;

  const Run& run(int index) const;

  const Room& room(int index) const;

  const std::vector<std::string>& problems() const;

};


#endif
