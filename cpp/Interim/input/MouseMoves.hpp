#ifndef MouseMoves_hpp
#define MouseMoves_hpp


class MouseMoves {
public:
  static const int CAPACITY = 64;

private:
  int _dxs[CAPACITY];
  int _dys[CAPACITY];
  int _first;
  int _count;

  int slot(int index) const;

  bool isFull() const;

  void addToLast(int dx, int dy);

public:
  MouseMoves();

  bool isEmpty() const;

  void add(int dx, int dy);

  int firstDX() const;

  int firstDY() const;

  void removeFirst();

};


#endif
