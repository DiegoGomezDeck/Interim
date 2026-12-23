#ifndef SnapshotFile_hpp
#define SnapshotFile_hpp

#include <map>
#include <string>


class SnapshotFile {
private:
  using Blocks = std::map<std::string, std::string>;

  Blocks _blocks;

  static Blocks blocksIn(const std::string& bytes);

  static std::string bytesOf(const Blocks& blocks);

  static std::string next(const std::string& bytes, size_t* at);

  static std::string number(unsigned long value);

  static std::string compressed(const std::string& bytes);

public:
  explicit SnapshotFile(const std::string& bytes);

  void carryRoom(const std::string& demo, const std::string& json);

  void carryPROMs(const std::map<std::string, std::string>& proms);

  std::string bytes() const;

};


#endif
