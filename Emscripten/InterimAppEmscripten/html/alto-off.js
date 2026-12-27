function AltoOff(machine, label, powerOn) {
  var element = document.createElement("div");
  var button  = document.createElement("button");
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
  text.textContent = "Power on";
  button.append(Icon("power"), text);
  element.append(button);
  show(false);
  enable(false);
  return { element: element, show: show, enable: enable, place: place };
}
