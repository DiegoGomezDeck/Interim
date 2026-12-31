#import "FrameTimers_iOS.hpp"

#import "FrameTimer_iOS.hpp"

#include <pthread.h>


std::unique_ptr<FrameTimer> FrameTimers_iOS::timerOf(const std::function<void()>& frame) {
  return std::make_unique<FrameTimer_iOS>(frame, FRAMES_PER_SECOND);
}

void FrameTimers_iOS::raiseThisThread() {
  pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
}
