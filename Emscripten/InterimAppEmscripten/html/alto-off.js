function AltoOff(machine, label, powerOn) {
  var SVG = "http://www.w3.org/2000/svg";

  var element = document.createElement("div");
  var button  = document.createElement("button");
  var icon    = document.createElementNS(SVG, "svg");
  var path    = document.createElementNS(SVG, "path");
  var text    = document.createElement("span");

  function show(isOff) {
    element.hidden = !isOff;
  }

  function enable(isStarted) {
    button.disabled = !isStarted;
  }

  function place(placed, isFocused) {
    element.classList.toggle("away", !placed.shown);
    element.classList.toggle("focused", isFocused);
    if (placed.shown) {
      element.style.width  = placed.screen.width + "px";
      element.style.height = placed.screen.height + "px";
    }
  }

  element.id        = "altoOff" + machine;
  element.className = "altoOff";
  button.type       = "button";
  button.setAttribute("aria-label", "Power on " + label);
  button.addEventListener("click", function() { powerOn(machine); });
  icon.setAttribute("viewBox", "0 0 16 16");
  icon.setAttribute("aria-hidden", "true");
  path.setAttribute("d", "M8 1.5v6M4.8 3.6a5.5 5.5 0 1 0 6.4 0");
  text.textContent = "Power on";
  icon.append(path);
  button.append(icon, text);
  element.append(button);
  show(false);
  enable(false);
  return { element: element, show: show, enable: enable, place: place };
}
