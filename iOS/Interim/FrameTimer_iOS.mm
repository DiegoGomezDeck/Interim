#import "FrameTimer_iOS.hpp"


static const char* const LANE_QUEUE   = "Interim.lane";
static const int         NO_PRIORITY  = 0;
static const uint64_t    LEEWAY_NANOS = NSEC_PER_MSEC;

FrameTimer_iOS::FrameTimer_iOS(const std::function<void()>& frame, int framesPerSecond) :
  _frame(frame),
  _queue(dispatch_queue_create(LANE_QUEUE, dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_USER_INTERACTIVE, NO_PRIORITY))),
  _timer(dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0, _queue))
{
  const uint64_t frameNanos = NSEC_PER_SEC / (uint64_t) framesPerSecond;
  dispatch_source_set_timer(_timer, dispatch_time(DISPATCH_TIME_NOW, (int64_t) frameNanos), frameNanos, LEEWAY_NANOS);
  dispatch_source_set_event_handler(_timer, ^{
    this->_frame();
  });
}

void FrameTimer_iOS::start() {
  dispatch_resume(_timer);
}

void FrameTimer_iOS::stop() {
  dispatch_source_cancel(_timer);
  dispatch_sync(_queue, ^{
  });
}
