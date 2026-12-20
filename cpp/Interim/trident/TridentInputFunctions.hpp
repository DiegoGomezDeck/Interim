#ifndef TridentInputFunctions_hpp
#define TridentInputFunctions_hpp

#include "trident/TridentController.hpp"
#include "trident/TridentFunctions.hpp"


class TridentInputFunctions : public TridentFunctions {
public:
  explicit TridentInputFunctions(TridentController* controller);

  void block();

};


#endif
