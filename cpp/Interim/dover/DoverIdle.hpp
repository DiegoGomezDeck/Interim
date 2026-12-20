#ifndef DoverIdle_hpp
#define DoverIdle_hpp

#include "dover/DoverEngineState.hpp"


class DoverIdle : public DoverEngineState {
public:
  void printRequest(DoverEngine* engine);

  void endOfCycle(DoverEngine* engine);

  bool feedsSheet() const;

};


#endif
