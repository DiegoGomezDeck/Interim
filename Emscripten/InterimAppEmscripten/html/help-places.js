function HelpPlaces(layer, openTheHelpOn) {
  var asked = "";

  function buttonOf(help, origin) {
    var button          = document.createElement("button");
    button.type         = "button";
    button.title        = help.label;
    button.style.left   = help.button.x - origin.x + "px";
    button.style.top    = help.button.y - origin.y + "px";
    button.style.width  = help.button.width + "px";
    button.style.height = help.button.height + "px";
    button.setAttribute("aria-label", help.label);
    button.addEventListener("click", function() { openTheHelpOn(help.section); });
    return button;
  }

  function place(places, origin) {
    var now = JSON.stringify([places, origin]);
    if (now !== asked) {
      asked = now;
      layer.replaceChildren.apply(layer, places.map(function(help) { return buttonOf(help, origin); }));
    }
  }

  return { place: place };
}
