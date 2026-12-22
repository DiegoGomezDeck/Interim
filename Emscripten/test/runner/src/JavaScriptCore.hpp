#ifndef JavaScriptCore_hpp
#define JavaScriptCore_hpp

#include <string>
#include <vector>


class JavaScriptCore {
private:
  static const size_t SCRIPT_START_LENGTH = 200;

  const std::string _executable;

public:
  explicit JavaScriptCore(const std::string& executable);

  static JavaScriptCore fromTheEnvironment();

  const std::string& executable() const;

  bool isAvailable() const;

  std::vector<std::string> syntaxErrors(const std::vector<std::string>& scripts) const;

};


#endif
