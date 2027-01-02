#ifndef MuAddresses_hpp
#define MuAddresses_hpp

#include <map>
#include <set>
#include <string>
#include <vector>


class MuAddresses {
private:
  std::map<std::string, int> _addresses;
  std::set<std::string>      _mentioned;
  std::set<std::string>      _placed;
  std::vector<bool>          _isTaken;

  void place(const std::vector<std::string>& names, const std::vector<int>& slots);

  bool isFree(int address) const;

  bool placeWhereFree(const std::vector<std::string>& names, const std::vector<int>& slots);

  int take(int address);

public:
  static constexpr int COUNT = 1024;

  MuAddresses();

  static std::vector<std::string> namesInBlock(const std::string& declaration);

  static std::vector<std::string> namesUnderMasks(const std::string& declaration);

  void predefine(const std::string& declaration);

  void predefineUnderMasks(const std::string& declaration);

  void mention(const std::string& label);

  int place(const std::string& label);

  int addressOf(const std::string& label) const;

};


#endif
