#include "RoomSpeakers.hpp"

#include "SharedConversions.hpp"


RoomSpeakers::RoomSpeakers(int altos, int framesPerSecond) :
  _speakers(),
  _loudness()
{
  for (int alto = 0; alto < altos; alto++) {
    _speakers.push_back(new ResamplingAudioSink(framesPerSecond));
  }
}

RoomSpeakers::~RoomSpeakers() {
  for (const ResamplingAudioSink* speaker : _speakers) {
    delete speaker;
  }
}

AudioSink* RoomSpeakers::speakerOf(int alto) const {
  return _speakers.at(SharedConversions::toIndex(alto));
}

void RoomSpeakers::focus(int alto) {
  _loudness.focus(alto);
}

float RoomSpeakers::nextLevel() {
  float sum = 0;
  for (int alto = 0; alto < SharedConversions::toInt(_speakers.size()); alto++) {
    sum += _speakers[SharedConversions::toIndex(alto)]->nextLevel() * _loudness.of(alto);
  }
  return sum;
}
