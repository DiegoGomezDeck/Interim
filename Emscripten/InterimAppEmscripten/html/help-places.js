function HelpPlaces(layer, touch) {
  var asked = "";
  var shown = [];

  function buttonOf(help, origin) {
    var button          = document.createElement("button");
    button.type         = "button";
    button.title        = help.label;
    button.style.left   = help.button.x - origin.x + "px";
    button.style.top    = help.button.y - origin.y + "px";
    button.style.width  = help.button.width + "px";
    button.style.height = help.button.height + "px";
    button.setAttribute("aria-label", help.label);
    button.addEventListener("click", function() { touch(help, button); });
    return button;
  }

  function ofThePrinterOf(machine) {
    return shown.find(function(help) { return help.printsFor === machine; });
  }

  function place(places, origin) {
    var now = JSON.stringify([places, origin]);
    if (now !== asked) {
      asked = now;
      shown = places;
      layer.replaceChildren.apply(layer, places.map(function(help) { return buttonOf(help, origin); }));
    }
  }

  return { place: place, ofThePrinterOf: ofThePrinterOf };
}
