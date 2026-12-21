#ifndef MachineFocusSpy_hpp
#define MachineFocusSpy_hpp

#include "room/MachineFocus.hpp"

#include <vector>


class MachineFocusSpy : public MachineFocus {
public:
  static constexpr int OVERVIEW = -1;

private:
  std::vector<int> _focuses;

public:
  MachineFocusSpy() :
    _focuses()
  {
  }

  void focus(int machine) override {
    _focuses.push_back(machine);
  }

  void overview() override {
    _focuses.push_back(OVERVIEW);
  }

  const std::vector<int>& focuses() const {
    return _focuses;
  }

};


#endif
