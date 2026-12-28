#import "FrameTimers_iOS.hpp"

#import "FrameTimer_iOS.hpp"


std::unique_ptr<FrameTimer> FrameTimers_iOS::timerOf(const std::function<void()>& frame) {
  return std::make_unique<FrameTimer_iOS>(frame, FRAMES_PER_SECOND);
}
