function RoomSchematic(layer) {
  var SVG     = "http://www.w3.org/2000/svg";
  var SIDE    = 24;
  var boxes   = document.createElementNS(SVG, "svg");
  var drawing = AltoDrawing(boxes);
  var signal  = document.createElementNS(SVG, "svg");
  var line    = AltoDrawing(signal);
  boxes.setAttribute("class", "boxes");
  boxes.setAttribute("aria-hidden", "true");
  signal.setAttribute("class", "signal");
  signal.setAttribute("aria-hidden", "true");

  function place(element, rect, origin) {
    element.style.left   = rect.x - origin.x + "px";
    element.style.top    = rect.y - origin.y + "px";
    element.style.width  = rect.width + "px";
    element.style.height = rect.height + "px";
    return element;
  }

  function piece(name, rect, origin) {
    var element       = document.createElement("div");
    element.className = name;
    return place(element, rect, origin);
  }

  function label(name, text, rect, origin) {
    var element      = piece(name, rect, origin);
    var word         = document.createElement("span");
    word.textContent = text;
    element.append(word);
    return element;
  }

  function pictureOf(lines) {
    var svg = document.createElementNS(SVG, "svg");
    svg.setAttribute("viewBox", [0, 0, SIDE, SIDE].join(" "));
    svg.setAttribute("aria-hidden", "true");
    lines.forEach(function(points) {
      var line = document.createElementNS(SVG, "polyline");
      line.setAttribute("points", points.join(" "));
      svg.append(line);
    });
    return svg;
  }

  function deviceOf(device, origin) {
    var icon = piece("device", device.icon, origin);
    icon.setAttribute("role", "img");
    icon.setAttribute("aria-label", device.name);
    icon.append(pictureOf(device.lines));
    return [icon].concat(device.showsName ? [label("deviceName", device.name, device.label, origin)] : []);
  }

  function toWholePixels(length) {
    return Math.round(length * window.devicePixelRatio) / window.devicePixelRatio;
  }

  function sharp(box, origin) {
    var left   = toWholePixels(box.rect.x - origin.x);
    var top    = toWholePixels(box.rect.y - origin.y);
    var right  = toWholePixels(box.rect.x - origin.x + box.rect.width);
    var bottom = toWholePixels(box.rect.y - origin.y + box.rect.height);
    return { rect: { x: left, y: top, width: right - left, height: bottom - top }, corner: box.corner, color: box.color, edge: box.edge };
  }

  function light(cable) {
    signal.classList.toggle("on", cable.isOn);
    if (cable.isOn) {
      signal.style.setProperty("--signal", "#" + cable.color.toString(16).padStart(6, "0"));
    }
  }

  function show(schematic, origin) {
    var names = schematic.cableName.map(function(rect) { return label("cableName", "Ethernet", rect, origin); });
    drawing.show(schematic.boxes.map(function(box) { return sharp(box, origin); }), { x: 0, y: 0 });
    line.show(schematic.signalLine.map(function(rect) { return sharp({ rect: rect, corner: 0, color: 0, edge: 0 }, origin); }), { x: 0, y: 0 });
    layer.replaceChildren.apply(layer, [boxes, signal].concat(names, schematic.devices.flatMap(function(device) { return deviceOf(device, origin); })));
  }

  return { show: show, light: light };
}
