#ifndef LockedRoomSpeakers_hpp
#define LockedRoomSpeakers_hpp

#include "audio/AudioSink.hpp"
#include "audio/LockedSpeaker.hpp"
#include "audio/RoomSpeakers.hpp"
#include "room/MachineFocus.hpp"

#include <memory>
#include <mutex>
#include <vector>


class LockedRoomSpeakers : public MachineFocus {
private:
  RoomSpeakers* const                         _room;
  std::mutex                                  _mutex;
  std::vector<std::unique_ptr<LockedSpeaker>> _speakers;

public:
  LockedRoomSpeakers(int altos, RoomSpeakers* room);

  LockedRoomSpeakers(const LockedRoomSpeakers&) = delete;

  LockedRoomSpeakers& operator=(const LockedRoomSpeakers&) = delete;

  AudioSink* speakerOf(int alto) const;

  void focus(int alto) override;

  void render(float* levels, int frames);

};


#endif
