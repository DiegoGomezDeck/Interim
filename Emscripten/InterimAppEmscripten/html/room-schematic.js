function RoomSchematic(layer) {
  var SVG  = "http://www.w3.org/2000/svg";
  var SIDE = 24;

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

  function drawing(lines) {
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
    icon.append(drawing(device.lines));
    return [piece("wire", device.wire, origin), icon].concat(device.showsName ? [label("deviceName", device.name, device.label, origin)] : []);
  }

  function show(schematic, origin) {
    function pieces(name, rects) {
      return rects.map(function(rect) { return piece(name, rect, origin); });
    }

    var names = schematic.cableName.map(function(rect) { return label("cableName", "Ethernet", rect, origin); });
    layer.replaceChildren.apply(layer, names.concat(
      pieces("drop", schematic.drops),
      pieces("cable", schematic.cable),
      pieces("terminator", schematic.terminators),
      pieces("transceiver", schematic.transceivers),
      schematic.devices.flatMap(function(device) { return deviceOf(device, origin); })
    ));
  }

  return { show: show };
}
