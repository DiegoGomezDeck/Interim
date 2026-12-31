#include "LockedRoomSpeakers.hpp"

#include "SharedConversions.hpp"
#include "audio/SoundMixer.hpp"


LockedRoomSpeakers::LockedRoomSpeakers(int altos, RoomSpeakers* room) :
  _room(room),
  _mutex(),
  _speakers()
{
  for (int alto = 0; alto < altos; alto++) {
    _speakers.push_back(std::make_unique<LockedSpeaker>(room->speakerOf(alto), &_mutex));
  }
}

AudioSink* LockedRoomSpeakers::speakerOf(int alto) const {
  return _speakers.at(SharedConversions::toIndex(alto)).get();
}

void LockedRoomSpeakers::focus(int alto) {
  const std::lock_guard<std::mutex> lock(_mutex);
  _room->focus(alto);
}

void LockedRoomSpeakers::render(float* levels, int frames) {
  const std::lock_guard<std::mutex> lock(_mutex);
  for (int frame = 0; frame < frames; frame++) {
    levels[frame] = SoundMixer::playable(_room->nextLevel());
  }
}
