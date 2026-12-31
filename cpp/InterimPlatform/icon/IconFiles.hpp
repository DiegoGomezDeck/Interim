#ifndef IconFiles_hpp
#define IconFiles_hpp

#include "icon/IconFile.hpp"

#include <ostream>
#include <string>
#include <vector>


class IconFiles {
private:
  static void writeAll(const std::string& repository);

  static void write(const std::string& path, const std::vector<unsigned char>& bytes);

public:
  static std::vector<IconFile> favicons();

  static std::vector<IconFile> all();

  static int run(const std::vector<std::string>& arguments, std::ostream& errors);

};


#endif
