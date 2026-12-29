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

void AudioSampleQueue::add(const StampedSample& sample) {
  if (isFull()) {
    remove();
  }
  _samples[SharedConversions::toIndex(indexAt(_size))] = sample;
  _size++;
}

bool AudioSampleQueue::isFull() const {
  return _size == SharedConversions::toInt(_samples.size());
}

const StampedSample& AudioSampleQueue::first() const {
  return _samples[SharedConversions::toIndex(_first)];
}

StampedSample AudioSampleQueue::remove() {
  const StampedSample sample = first();
  _first = indexAt(1);
  _size--;
  return sample;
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
