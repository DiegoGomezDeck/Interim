#ifndef SnapshotBytes_hpp
#define SnapshotBytes_hpp

#include <string>
#include <vector>


class SnapshotBytes {
public:
  static std::vector<unsigned char> readFrom(const std::string& path);

  static void writeTo(const std::string& path, const std::vector<unsigned char>& bytes);

};


#endif
