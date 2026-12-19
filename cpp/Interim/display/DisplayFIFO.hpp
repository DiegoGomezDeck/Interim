#ifndef DisplayFIFO_hpp
#define DisplayFIFO_hpp


class DisplayFIFO {
private:
  static const int CAPACITY   = 16;
  static const int FULL_WORDS = 12;

  unsigned short _words[CAPACITY];
  int            _first;
  int            _count;

public:
  DisplayFIFO();

  bool isEmpty() const;

  bool isFull() const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

};


#endif
