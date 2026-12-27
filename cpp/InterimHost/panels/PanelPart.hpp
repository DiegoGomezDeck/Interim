#ifndef PanelPart_hpp
#define PanelPart_hpp


class PanelPart {
private:
  static constexpr double TITLE_HEIGHT = 44;

  bool   _isOpen;
  double _shownHeight;

  PanelPart(bool isOpen, double shownHeight);

public:
  static PanelPart open(double shownHeight);

  static PanelPart folded();

  static double titleHeight();

  bool isOpen() const;

  double shownHeight() const;

  double height() const;

};


#endif
