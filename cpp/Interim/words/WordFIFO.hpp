#ifndef WordFIFO_hpp
#define WordFIFO_hpp


class WordFIFO {
private:
  static const int CAPACITY = 16;

  unsigned short _words[CAPACITY];
  int            _first;
  int            _count;

public:
  WordFIFO();

  bool isEmpty() const;

  int count() const;

  void load(unsigned short word);

  unsigned short take();

  void clear();

};


#endif
