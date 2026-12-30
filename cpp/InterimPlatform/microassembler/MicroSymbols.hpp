#ifndef MicroSymbols_hpp
#define MicroSymbols_hpp

#include <map>
#include <string>


class MicroSymbols {
private:
  static const int REGISTERS = 0100;
  static const int M         = 040;

  std::map<std::string, int> _constants;
  std::map<std::string, int> _registers;

  static int number(const std::string& text);

  int term(const std::string& text) const;

  void requireNew(const std::string& name) const;

public:
  static const int FIRST_S = 040;

  MicroSymbols();

  void defineConstant(const std::string& name, const std::string& expression);

  void defineRegister(const std::string& name, const std::string& expression);

  bool isRegister(const std::string& name) const;

  int registerNumber(const std::string& name) const;

  unsigned short constant(const std::string& text) const;

  int valueOf(const std::string& expression) const;

};


#endif
