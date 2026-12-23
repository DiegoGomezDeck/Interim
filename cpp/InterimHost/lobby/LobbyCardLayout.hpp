#ifndef LobbyCardLayout_hpp
#define LobbyCardLayout_hpp

#include "lobby/LobbyCardShape.hpp"
#include "panels/PageRect.hpp"

#include <vector>


class LobbyCardLayout {
private:
  static constexpr double GAP             = 6;
  static constexpr double GAP_OVER_TRAITS = 8;

  const LobbyCardShape      _shape;
  const std::vector<double> _textHeights;
  const double              _traitsHeight;

  static double withGap(double height);

  double textTop(int text) const;

  double textsBottom() const;

public:
  LobbyCardLayout(const LobbyCardShape& shape, const std::vector<double>& textHeights, double traitsHeight);

  double height() const;

  PageRect textFrame(int text) const;

  PageRect traitsFrame(double cardHeight) const;

};


#endif
