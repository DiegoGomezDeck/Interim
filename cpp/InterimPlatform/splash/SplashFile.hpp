#ifndef SplashFile_hpp
#define SplashFile_hpp

#include <ostream>
#include <string>
#include <vector>


class SplashFile {
private:
  static void write(const std::string& motto, int scale, const std::string& path);

public:
  static int run(const std::vector<std::string>& arguments, std::ostream& errors);

};


#endif
