#ifndef InputRest_hpp
#define InputRest_hpp

#include "input/InputObserver.hpp"


class InputRest : public InputObserver {
private:
  bool _known;

public:
  InputRest();

  void inputArrived();

  void remember();

  bool isKnown() const;

};


#endif
