#include "AudioSampleQueue.hpp"


AudioSampleQueue::AudioSampleQueue(int capacity) :
  _samples((size_t) capacity),
  _first(0),
  _size(0)
{
}

bool AudioSampleQueue::isEmpty() const {
  return _size == 0;
}

void AudioSampleQueue::add(const StampedSample& sample) {
  if (isFull()) {
    remove();
  }
  _samples[(size_t) indexAt(_size)] = sample;
  _size++;
}

bool AudioSampleQueue::isFull() const {
  return _size == (int) _samples.size();
}

const StampedSample& AudioSampleQueue::first() const {
  return _samples[(size_t) _first];
}

StampedSample AudioSampleQueue::remove() {
  const StampedSample sample = first();
  _first = indexAt(1);
  _size--;
  return sample;
}

void AudioSampleQueue::removeStoredAfter(long long cycle) {
  while (!isEmpty() && last().cycle > cycle) {
    _size--;
  }
}

const StampedSample& AudioSampleQueue::last() const {
  return _samples[(size_t) indexAt(_size - 1)];
}

int AudioSampleQueue::indexAt(int position) const {
  return (_first + position) % (int) _samples.size();
}
