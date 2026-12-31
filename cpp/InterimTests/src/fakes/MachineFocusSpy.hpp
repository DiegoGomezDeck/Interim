#ifndef MachineFocusSpy_hpp
#define MachineFocusSpy_hpp

#include "room/MachineFocus.hpp"

#include <vector>


class MachineFocusSpy : public MachineFocus {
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

  const std::vector<int>& focuses() const {
    return _focuses;
  }

};


#endif
