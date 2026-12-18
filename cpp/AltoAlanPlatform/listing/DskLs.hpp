#ifndef DskLs_hpp
#define DskLs_hpp

#include <ostream>
#include <string>
#include <vector>


class DskLs {
private:
  static const int SUCCESS = 0;
  static const int FAILURE = 1;

public:
  static int run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err);

};


#endif
