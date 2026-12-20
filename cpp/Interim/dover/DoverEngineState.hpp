#ifndef DoverEngineState_hpp
#define DoverEngineState_hpp

class DoverEngine;


class DoverEngineState {
public:
  virtual ~DoverEngineState() {
  }

  virtual void printRequest(DoverEngine* engine) = 0;

  virtual void endOfCycle(DoverEngine* engine) = 0;

  virtual bool feedsSheet() const = 0;

};


#endif
