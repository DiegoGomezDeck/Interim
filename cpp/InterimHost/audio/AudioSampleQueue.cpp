#include "AudioSampleQueue.hpp"

#include "SharedConversions.hpp"


AudioSampleQueue::AudioSampleQueue(int capacity) :
  _samples(),
  _first(0),
  _size(0)
{
  for (int place = 0; place < capacity; place++) {
    _samples.push_back(StampedSample(0, 0));
  }
}

bool AudioSampleQueue::isEmpty() const {
  return _size == 0;
}

void AudioSampleQueue::add(long long cycle, unsigned short sample) {
  if (isFull()) {
    removeFirst();
  }
  _samples[SharedConversions::toIndex(indexAt(_size))].restamp(cycle, sample);
  _size++;
}

bool AudioSampleQueue::isFull() const {
  return _size == SharedConversions::toInt(_samples.size());
}

const StampedSample& AudioSampleQueue::first() const {
  return _samples[SharedConversions::toIndex(_first)];
}

void AudioSampleQueue::removeFirst() {
  _first = indexAt(1);
  _size--;
}

void AudioSampleQueue::removeStoredAfter(long long cycle) {
  while (!isEmpty() && last().cycle() > cycle) {
    _size--;
  }
}

const StampedSample& AudioSampleQueue::last() const {
  return _samples[SharedConversions::toIndex(indexAt(_size - 1))];
}

int AudioSampleQueue::indexAt(int position) const {
  return (_first + position) % SharedConversions::toInt(_samples.size());
}
