#ifndef RingIndex_hpp
#define RingIndex_hpp


class RingIndex {
private:
  const int _capacity;
  int       _first;
  int       _count;

public:
  explicit RingIndex(int capacity);

  bool isEmpty() const;

  bool isFull() const;

  int count() const;

  int slot(int index) const;

  int firstSlot() const;

  int lastSlot() const;

  int addSlot();

  void removeFirst();

  void removeLast();

  void clear();

};


#endif
