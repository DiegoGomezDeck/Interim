#ifndef BoxShadow_hpp
#define BoxShadow_hpp


class BoxShadow {
private:
  double _unit;

public:
  static constexpr double OPACITY = 0.55;

  explicit BoxShadow(double unit);

  static BoxShadow none();

  bool isNone() const;

  double x() const;

  double y() const;

  double blur() const;

  BoxShadow scaledBy(double scale) const;

};


#endif
