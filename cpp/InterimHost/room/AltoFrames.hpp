#ifndef AltoFrames_hpp
#define AltoFrames_hpp

#include "panels/PageRect.hpp"


class AltoFrames {
private:
  const PageRect _body;
  const PageRect _monitor;
  const PageRect _base;
  const PageRect _side;
  const PageRect _screen;
  const PageRect _group;

  AltoFrames(const PageRect& body, const PageRect& monitor, const PageRect& base, const PageRect& side, const PageRect& screen, const PageRect& group);

public:
  AltoFrames(const PageRect& body, const PageRect& monitor, const PageRect& base, const PageRect& side, const PageRect& screen);

  static AltoFrames ofTheScreen(const PageRect& screen);

  AltoFrames withGroup(const PageRect& group) const;

  const PageRect& group() const;

  const PageRect& body() const;

  const PageRect& monitor() const;

  const PageRect& base() const;

  const PageRect& side() const;

  const PageRect& screen() const;

  bool operator==(const AltoFrames& other) const;

};


#endif
