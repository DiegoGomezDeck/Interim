#ifndef SpreadingWidth_hpp
#define SpreadingWidth_hpp


class SpreadingWidth {
private:
  double _least;
  double _way;
  double _gap;

  SpreadingWidth(double least, double way, double gap);

public:
  static SpreadingWidth none();

  static SpreadingWidth fixed(double width);

  static SpreadingWidth from(double least, double way, double gap);

  bool isNone() const;

  bool spreads() const;

  double least() const;

  double leastAt(double zoom) const;

  double widestAt(double zoom) const;

  double within(double room, double zoom) const;

};


#endif
