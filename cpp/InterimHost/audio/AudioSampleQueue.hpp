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

  void add(long long cycle, unsigned short sample);

  const StampedSample& first() const;

  void removeFirst();

  void removeStoredAfter(long long cycle);

};


#endif
