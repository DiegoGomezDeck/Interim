function AltoDrawing(layer) {
  var SVG   = "http://www.w3.org/2000/svg";
  var LINE  = "#121417";
  var shown = "[]";

  function made(name, values) {
    var element = document.createElementNS(SVG, name);
    Object.keys(values).forEach(function(value) { element.setAttribute(value, values[value]); });
    return element;
  }

  function blurNamed(blur) {
    return layer.id + "Blur" + String(blur).replace(".", "_");
  }

  function filterOf(blur) {
    var filter = made("filter", { id: blurNamed(blur), x: "-50%", y: "-50%", width: "200%", height: "200%" });
    filter.append(made("feGaussianBlur", { stdDeviation: blur }));
    return filter;
  }

  function filtersFor(boxes) {
    var blurs = boxes.filter(function(box) { return box.shadow; }).map(function(box) { return box.shadow.blur; });
    return Array.from(new Set(blurs)).map(filterOf);
  }

  function shadowOf(box, origin) {
    var shadow = box.shadow;
    return made("rect", { "class": "shadow", x: box.rect.x - origin.x + shadow.x, y: box.rect.y - origin.y + shadow.y, width: box.rect.width, height: box.rect.height, rx: box.corner, "fill-opacity": shadow.opacity, filter: "url(#" + blurNamed(shadow.blur) + ")" });
  }

  function shapeOf(box, origin) {
    var inset  = box.edge / 2;
    var values = { x: box.rect.x - origin.x + inset, y: box.rect.y - origin.y + inset, width: box.rect.width - box.edge, height: box.rect.height - box.edge, rx: Math.max(0, box.corner - inset), fill: "#" + box.color.toString(16).padStart(6, "0") };
    if (box.edge > 0) {
      values.stroke          = LINE;
      values["stroke-width"] = box.edge;
    }
    return made("rect", values);
  }

  function show(boxes, origin) {
    var asked = JSON.stringify([boxes, origin]);
    if (asked === shown) {
      return;
    }
    shown = asked;
    layer.replaceChildren.apply(layer, filtersFor(boxes).concat(boxes.map(function(box) { return box.shadow ? shadowOf(box, origin) : shapeOf(box, origin); })));
  }

  return { show: show };
}
