#ifndef AltoFrames_hpp
#define AltoFrames_hpp

#include "panels/PageRect.hpp"


class AltoFrames {
private:
  PageRect _body;
  PageRect _monitor;
  PageRect _base;
  PageRect _side;
  PageRect _screen;
  PageRect _group;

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
