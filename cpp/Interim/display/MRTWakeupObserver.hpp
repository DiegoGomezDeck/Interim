#ifndef MRTWakeupObserver_hpp
#define MRTWakeupObserver_hpp


class MRTWakeupObserver {
public:
  virtual ~MRTWakeupObserver() {
  }

  virtual void mrtWakeup() = 0;

};


#endif
