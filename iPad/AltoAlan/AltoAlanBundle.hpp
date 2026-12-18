#ifndef AltoAlanBundle_hpp
#define AltoAlanBundle_hpp

#include <string>


class AltoAlanBundle {
private:
  static std::string folder(const std::string& name);

public:
  static std::string promFolder();

  static std::string diskPath(const std::string& name);

  static std::string runFolder();

  static std::string restrictedFolder();

};


#endif
