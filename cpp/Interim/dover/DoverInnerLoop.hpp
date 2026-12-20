#ifndef DoverInnerLoop_hpp
#define DoverInnerLoop_hpp

#include "dover/DoverEngineState.hpp"


class DoverInnerLoop : public DoverEngineState {
public:
  void printRequest(DoverEngine* engine);

  void endOfCycle(DoverEngine* engine);

  bool feedsSheet() const;

};


#endif
