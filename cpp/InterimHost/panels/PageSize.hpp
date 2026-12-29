#ifndef PageSize_hpp
#define PageSize_hpp


class PageSize {
private:
  double _width;
  double _height;

public:
  PageSize(double width, double height);

  double width() const;

  double height() const;

  bool operator==(const PageSize& other) const;

};


#endif
