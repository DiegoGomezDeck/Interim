#ifndef DoverColdStart_hpp
#define DoverColdStart_hpp

#include "dover/DoverEngineState.hpp"


class DoverColdStart : public DoverEngineState {
public:
  void printRequest(DoverEngine* engine);

  void endOfCycle(DoverEngine* engine);

  bool feedsSheet() const;

};


#endif
