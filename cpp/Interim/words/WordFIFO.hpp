#ifndef WordFIFO_hpp
#define WordFIFO_hpp


class WordFIFO {
public:
  static const int CAPACITY = 16;

private:
  unsigned short _words[CAPACITY];
  int            _first;
  int            _count;

public:
  WordFIFO();

  bool isEmpty() const;

  bool isFull() const;

  int count() const;

  unsigned short first() const;

  unsigned short word(int index) const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

};


#endif
