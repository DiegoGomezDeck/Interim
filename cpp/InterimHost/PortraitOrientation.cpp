#include "PortraitOrientation.hpp"


void PortraitOrientation::arrange(EdgePanels* panels) const {
  panels->unpin(Edge::RIGHT);
}
