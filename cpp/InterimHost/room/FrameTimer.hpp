#ifndef FrameTimer_hpp
#define FrameTimer_hpp


class FrameTimer {
public:
  virtual ~FrameTimer() {
  }

  virtual void start() = 0;

  virtual void stop() = 0;

};


#endif
