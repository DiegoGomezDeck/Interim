#ifndef PanelChange_hpp
#define PanelChange_hpp

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"


class PanelChange {
private:
  enum class Kind {
    NONE,
    SHOW,
    HIDE
  };

  Kind _kind;
  Edge _edge;

  PanelChange(Kind kind, Edge edge);

public:
  static PanelChange none();

  static PanelChange show(Edge edge);

  static PanelChange hide(Edge edge);

  bool isNone() const;

  void applyTo(EdgePanels* panels) const;

  bool operator==(const PanelChange& other) const;

};


#endif
