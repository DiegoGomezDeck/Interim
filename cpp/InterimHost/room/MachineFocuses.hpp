#ifndef MachineFocuses_hpp
#define MachineFocuses_hpp

#include "room/MachineFocus.hpp"

#include <vector>


class MachineFocuses : public MachineFocus {
private:
  std::vector<MachineFocus*> _focuses;

public:
  explicit MachineFocuses(MachineFocus* first);

  void add(MachineFocus* focus);

  void focus(int machine) override;

};


#endif
