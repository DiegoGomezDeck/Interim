#ifndef MemoryBoards_hpp
#define MemoryBoards_hpp


class MemoryBoards {
private:
  static const int WORDS = 01000000;

  unsigned short _words[WORDS];

public:
  MemoryBoards();

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

};


#endif
