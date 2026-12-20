#ifndef PARTWakeup_hpp
#define PARTWakeup_hpp


class PARTWakeup {
public:
  virtual ~PARTWakeup() {
  }

  virtual void wakePART() = 0;

};


#endif
