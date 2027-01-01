function DrawnDevices(layer) {
  function place(name, rect, origin) {
    var element          = document.createElement("div");
    element.className    = name;
    element.style.left   = rect.x - origin.x + "px";
    element.style.top    = rect.y - origin.y + "px";
    element.style.width  = rect.width + "px";
    element.style.height = rect.height + "px";
    return element;
  }

  function pictureOf(device, origin) {
    var picture = place("device", device.frame, origin);
    picture.setAttribute("role", "img");
    picture.setAttribute("aria-label", device.name);
    return picture;
  }

  function wordIn(name, rect, text, letterSize, origin) {
    var label              = place(name, rect, origin);
    var word               = document.createElement("span");
    word.textContent       = text;
    label.style.fontSize   = letterSize + "px";
    label.style.lineHeight = rect.height + "px";
    label.setAttribute("aria-hidden", "true");
    label.append(word);
    return label;
  }

  function labelOf(device, origin) {
    return wordIn("deviceName", device.label, device.name, device.nameSize, origin);
  }

  function packOf(device, origin) {
    return device.pack ? [wordIn("packLabel", device.pack.place, device.pack.text, device.pack.letterSize, origin)] : [];
  }

  function show(devices, origin) {
    layer.replaceChildren.apply(layer, devices.flatMap(function(device) {
      return [pictureOf(device, origin), labelOf(device, origin)].concat(packOf(device, origin));
    }));
  }

  return { show: show };
}
