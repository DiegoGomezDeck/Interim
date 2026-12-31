#ifndef SoundWaves_hpp
#define SoundWaves_hpp

#include "panels/PageRect.hpp"

#include <vector>


class SoundWaves {
private:
  static constexpr double LEAST_REACH      = 22;
  static constexpr double REACH_OF_A_FRAME = 0.55;

  PagePoint             _centre;
  double                _nearest;
  double                _farthest;
  std::vector<PageRect> _covers;

  SoundWaves();

public:
  static constexpr double LINE = 2.5;

  SoundWaves(const PageRect& device, const PagePoint& centre, const std::vector<PageRect>& covers);

  static SoundWaves none();

  const PagePoint& centre() const;

  double nearest() const;

  double farthest() const;

  const std::vector<PageRect>& covers() const;

  bool operator==(const SoundWaves& other) const;

};


#endif
