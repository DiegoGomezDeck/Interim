#ifndef TridentOutputFunctions_hpp
#define TridentOutputFunctions_hpp

#include "trident/TridentController.hpp"
#include "trident/TridentFunctions.hpp"


class TridentOutputFunctions : public TridentFunctions {
public:
  explicit TridentOutputFunctions(TridentController* controller);

  void block();

};


#endif
