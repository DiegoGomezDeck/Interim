#ifndef Snapshot_hpp
#define Snapshot_hpp


class Snapshot {
private:
  static const int CAPACITY = 010000000;

  unsigned short _words[CAPACITY];
  int            _size;

public:
  Snapshot();

  int size() const;

  unsigned short word(int index) const;

  void append(unsigned short word);

  void replace(int index, unsigned short word);

};


#endif
