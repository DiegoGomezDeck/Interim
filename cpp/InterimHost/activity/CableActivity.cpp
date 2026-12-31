#include "CableActivity.hpp"


CableActivity::CableActivity() :
  _isSending(false),
  _isReceiving(false),
  _hasCollided(false)
{
}

void CableActivity::wordSent() {
  _isSending = true;
}

void CableActivity::wordReceived() {
  _isReceiving = true;
}

void CableActivity::collided() {
  _hasCollided = true;
}

void CableActivity::startFrame() {
  _isSending   = false;
  _isReceiving = false;
  _hasCollided = false;
}

bool CableActivity::isSending() const {
  return _isSending;
}

bool CableActivity::isReceiving() const {
  return _isReceiving;
}

bool CableActivity::hasCollided() const {
  return _hasCollided;
}
