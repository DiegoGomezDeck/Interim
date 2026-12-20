#ifndef DoverEngineState_hpp
#define DoverEngineState_hpp

class DoverEngine;


class DoverEngineState {
public:
  virtual ~DoverEngineState() {
  }

  virtual void printRequest(DoverEngine* engine) = 0;

};


#endif
