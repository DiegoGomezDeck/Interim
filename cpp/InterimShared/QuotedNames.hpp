#ifndef QuotedNames_hpp
#define QuotedNames_hpp

#include <string>
#include <vector>


class QuotedNames {
private:
  static std::string separatorBefore(int index, int size);

public:
  static std::string listed(const std::vector<std::string>& names);

};


#endif
