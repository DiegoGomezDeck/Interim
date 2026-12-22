function AltoTitle(machine, label, toggleCard, toggleAlone) {
  var ALONE_ICON = "M7 1h4v4M11 1 7 5M5 11H1V7M1 11l4-4";
  var ROOM_ICON  = "M11 5H7V1M7 5l4-4M1 7h4v4M5 7l-4 4";
  var SVG        = "http://www.w3.org/2000/svg";

  var element = document.createElement("div");
  var name    = document.createElement("button");
  var text    = document.createElement("span");
  var alone   = document.createElement("button");
  var icon    = document.createElementNS(SVG, "svg");
  var path    = document.createElementNS(SVG, "path");

  function show(placed, isTurned, isFocused, isAlone) {
    element.classList.toggle("away", !placed.shown);
    element.classList.toggle("focused", isFocused);
    element.classList.toggle("turned", isTurned);
    if (placed.shown) {
      element.style.maxWidth  = isTurned ? "" : placed.title.width + "px";
      element.style.maxHeight = isTurned ? placed.title.height + "px" : "";
    }
    path.setAttribute("d", isAlone ? ROOM_ICON : ALONE_ICON);
    alone.title = isAlone ? "Show the room again" : "Show only this Alto";
    alone.setAttribute("aria-label", alone.title);
  }

  function showCard(isOpen) {
    name.setAttribute("aria-expanded", isOpen);
  }

  element.id        = "altoTitle" + machine;
  element.className = "altoTitle";
  name.type         = "button";
  name.className    = "name";
  name.title        = "What this Alto is and does";
  text.textContent  = label;
  alone.type        = "button";
  alone.className   = "alone";
  icon.setAttribute("viewBox", "0 0 12 12");
  icon.append(path);
  name.append(text);
  alone.append(icon);
  element.append(name, alone);
  name.setAttribute("aria-controls", "altoCard" + machine);
  showCard(false);
  name.addEventListener("click", function() { toggleCard(machine); });
  alone.addEventListener("click", function() { toggleAlone(machine); });
  return { element: element, show: show, showCard: showCard };
}
