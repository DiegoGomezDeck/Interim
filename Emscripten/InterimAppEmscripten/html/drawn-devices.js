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

  function labelOf(device, origin) {
    var label              = place("deviceName", device.label, origin);
    var word               = document.createElement("span");
    word.textContent       = device.name;
    label.style.fontSize   = device.nameSize + "px";
    label.style.lineHeight = device.label.height + "px";
    label.classList.toggle("onPlate", device.hasNamePlate);
    label.setAttribute("aria-hidden", "true");
    label.append(word);
    return label;
  }

  function show(devices, origin) {
    layer.replaceChildren.apply(layer, devices.flatMap(function(device) {
      return [pictureOf(device, origin)].concat(device.showsName ? [labelOf(device, origin)] : []);
    }));
  }

  return { show: show };
}
