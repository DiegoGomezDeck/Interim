function Icon(name) {
  var SVG  = "http://www.w3.org/2000/svg";
  var icon = document.createElementNS(SVG, "svg");
  var use  = document.createElementNS(SVG, "use");

  icon.setAttribute("class", "icon");
  icon.setAttribute("aria-hidden", "true");
  use.setAttribute("href", "#icon-" + name);
  icon.append(use);
  return icon;
}
