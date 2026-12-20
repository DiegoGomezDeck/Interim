#ifndef DoverRunout_hpp
#define DoverRunout_hpp

#include "dover/DoverEngineState.hpp"


class DoverRunout : public DoverEngineState {
public:
  void printRequest(DoverEngine* engine);

  void endOfCycle(DoverEngine* engine);

  bool feedsSheet() const;

};


#endif
