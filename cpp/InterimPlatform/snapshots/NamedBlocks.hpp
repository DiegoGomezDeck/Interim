#ifndef NamedBlocks_hpp
#define NamedBlocks_hpp

#include <map>
#include <stddef.h>
#include <string>
#include <vector>


class NamedBlocks {
private:
  static const int LENGTH_BYTES = 4;
  static const int BYTE_BITS    = 8;

  std::map<std::string, std::vector<unsigned char>> _blocks;

  static void append(const std::vector<unsigned char>& part, std::vector<unsigned char>* bytes);

  static std::vector<unsigned char> partAt(const std::vector<unsigned char>& bytes, size_t at);

  static size_t lengthAt(const std::vector<unsigned char>& bytes, size_t at);

public:
  NamedBlocks();

  NamedBlocks(const NamedBlocks& that);

  explicit NamedBlocks(const std::vector<unsigned char>& bytes);

  void add(const std::string& name, const std::vector<unsigned char>& block);

  void remove(const std::string& name);

  bool has(const std::string& name) const;

  const std::vector<unsigned char>& at(const std::string& name) const;

  std::vector<unsigned char> bytes() const;

};


#endif
