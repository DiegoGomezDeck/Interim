#ifndef PagePoint_hpp
#define PagePoint_hpp


class PagePoint {
private:
  double _x;
  double _y;

public:
  PagePoint(double x, double y);

  double x() const;

  double y() const;

  bool operator==(const PagePoint& other) const;

};


#endif
