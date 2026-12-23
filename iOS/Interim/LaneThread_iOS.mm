#import "LaneThread_iOS.hpp"

#include <mutex>


static const char* const LANE_QUEUE   = "Interim.lane";
static const int         NO_PRIORITY  = 0;
static const uint64_t    LEEWAY_NANOS = NSEC_PER_MSEC;

LaneThread_iOS::LaneThread_iOS(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock, LaneLock* lock, int framesPerSecond) :
  _turns(lane, stepped, cycled, clock),
  _lock(lock),
  _queue(dispatch_queue_create(LANE_QUEUE, dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_USER_INTERACTIVE, NO_PRIORITY))),
  _timer(dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0, _queue))
{
  const uint64_t frameNanos = NSEC_PER_SEC / (uint64_t) framesPerSecond;
  dispatch_source_set_timer(_timer, dispatch_time(DISPATCH_TIME_NOW, (int64_t) frameNanos), frameNanos, LEEWAY_NANOS);
  dispatch_source_set_event_handler(_timer, ^{
    this->step();
  });
}

void LaneThread_iOS::step() {
  const std::lock_guard<LaneLock> locked(*_lock);
  _turns.step();
}

void LaneThread_iOS::start() {
  dispatch_resume(_timer);
}

void LaneThread_iOS::awaitSilence() {
  _turns.awaitSilence();
}

void LaneThread_iOS::stop() {
  dispatch_source_cancel(_timer);
  dispatch_sync(_queue, ^{
  });
}
