#ifndef AudioSampleQueue_hpp
#define AudioSampleQueue_hpp

#include "audio/StampedSample.hpp"

#include <vector>


class AudioSampleQueue {
private:
  std::vector<StampedSample> _samples;
  int                        _first;
  int                        _size;

  bool isFull() const;

  int indexAt(int position) const;

  const StampedSample& last() const;

public:
  explicit AudioSampleQueue(int capacity);

  bool isEmpty() const;

  void add(const StampedSample& sample);

  const StampedSample& first() const;

  StampedSample remove();

  void removeStoredAfter(long long cycle);

};


#endif
