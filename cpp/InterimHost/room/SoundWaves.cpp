#include "SoundWaves.hpp"

#include <algorithm>


SoundWaves::SoundWaves(const PageRect& device, const PagePoint& centre, const std::vector<PageRect>& covers) :
  _centre(centre),
  _nearest(std::min(device.width(), device.height()) / 2),
  _farthest(_nearest + std::max(LEAST_REACH, REACH_OF_A_FRAME * std::max(device.width(), device.height()))),
  _covers(covers)
{
}

SoundWaves::SoundWaves() :
  _centre(0, 0),
  _nearest(0),
  _farthest(0),
  _covers()
{
}

SoundWaves SoundWaves::none() {
  return SoundWaves();
}

const PagePoint& SoundWaves::centre() const {
  return _centre;
}

double SoundWaves::nearest() const {
  return _nearest;
}

double SoundWaves::farthest() const {
  return _farthest;
}

const std::vector<PageRect>& SoundWaves::covers() const {
  return _covers;
}

bool SoundWaves::operator==(const SoundWaves& other) const {
  return _centre == other._centre && _nearest == other._nearest && _farthest == other._farthest && _covers == other._covers;
}
