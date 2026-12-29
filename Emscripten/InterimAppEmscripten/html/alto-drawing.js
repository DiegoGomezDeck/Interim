function AltoDrawing(layer) {
  var SVG   = "http://www.w3.org/2000/svg";
  var LINE  = "#121417";
  var shown = "[]";

  function shapeOf(box, origin) {
    var rect   = document.createElementNS(SVG, "rect");
    var inset  = box.edge / 2;
    var values = { x: box.rect.x - origin.x + inset, y: box.rect.y - origin.y + inset, width: box.rect.width - box.edge, height: box.rect.height - box.edge, rx: Math.max(0, box.corner - inset), fill: "#" + box.color.toString(16).padStart(6, "0") };
    if (box.edge > 0) {
      values.stroke          = LINE;
      values["stroke-width"] = box.edge;
    }
    Object.keys(values).forEach(function(name) { rect.setAttribute(name, values[name]); });
    return rect;
  }

  function show(boxes, origin) {
    var asked = JSON.stringify([boxes, origin]);
    if (asked === shown) {
      return;
    }
    shown = asked;
    layer.replaceChildren.apply(layer, boxes.map(function(box) { return shapeOf(box, origin); }));
  }

  return { show: show };
}
