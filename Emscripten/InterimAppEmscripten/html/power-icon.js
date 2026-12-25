function PowerIcon() {
  var icon = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  var path = document.createElementNS("http://www.w3.org/2000/svg", "path");

  icon.setAttribute("viewBox", "0 0 16 16");
  icon.setAttribute("aria-hidden", "true");
  path.setAttribute("d", "M8 1.5v6M4.8 3.6a5.5 5.5 0 1 0 6.4 0");
  icon.append(path);
  return icon;
}
