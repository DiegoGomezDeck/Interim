function DeskParts(layer, openTheHelpOn) {
  var asked = "";

  function buttonOf(part, origin) {
    var button          = document.createElement("button");
    button.type         = "button";
    button.title        = part.label;
    button.style.left   = part.button.x - origin.x + "px";
    button.style.top    = part.button.y - origin.y + "px";
    button.style.width  = part.button.width + "px";
    button.style.height = part.button.height + "px";
    button.setAttribute("aria-label", part.label);
    button.addEventListener("click", function() { openTheHelpOn(part.section); });
    return button;
  }

  function place(parts, origin) {
    var now = JSON.stringify([parts, origin]);
    if (now !== asked) {
      asked = now;
      layer.replaceChildren.apply(layer, parts.map(function(part) { return buttonOf(part, origin); }));
    }
  }

  return { place: place };
}
