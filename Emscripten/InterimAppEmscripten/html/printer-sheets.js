function PrinterSheets(layer, nameOf, open) {
  var SVG     = "http://www.w3.org/2000/svg";
  var printed = {};
  var places  = [];
  var origin  = { x: 0, y: 0 };
  var asked   = "";

  function positioned(element, rect, from) {
    element.style.left   = rect.x - from.x + "px";
    element.style.top    = rect.y - from.y + "px";
    element.style.width  = rect.width + "px";
    element.style.height = rect.height + "px";
    return element;
  }

  function pathOf(steps, className) {
    var path = document.createElementNS(SVG, "path");
    path.setAttribute("d", steps);
    path.setAttribute("class", className);
    return path;
  }

  function markOf(place, sheets) {
    var mark   = document.createElementNS(SVG, "svg");
    var number = document.createElementNS(SVG, "text");
    var width  = place.mark.width;
    var height = place.mark.height;
    var fold   = width * place.fold;
    var size   = width * place.digits * (sheets > 99 ? 0.7 : 1);
    mark.setAttribute("class", "sheetsMark");
    number.setAttribute("x", width / 2);
    number.setAttribute("y", height / 2 + size * 0.4);
    number.setAttribute("font-size", size);
    number.textContent = sheets;
    mark.append(pathOf("M0 0H" + (width - fold) + "L" + width + " " + fold + "V" + height + "H0Z", "paper"), pathOf("M" + (width - fold) + " 0V" + fold + "H" + width + "Z", "fold"), number);
    return positioned(mark, place.mark, origin);
  }

  function boxOf(place, urls, isNew) {
    var box = document.createElement("div");
    box.className = "sheetsBox";
    urls.slice(-place.pile.length).forEach(function(url, index, shown) {
      var image = document.createElement("img");
      image.src = url;
      image.alt = "";
      image.classList.toggle("comesOut", isNew && index === shown.length - 1);
      box.append(positioned(image, place.pile[place.pile.length - shown.length + index], place.box));
    });
    return positioned(box, place.box, origin);
  }

  function buttonOf(place, sheets) {
    var button  = document.createElement("button");
    button.type = "button";
    button.setAttribute("aria-label", "Open the " + (sheets === 1 ? "sheet" : sheets + " sheets") + " printed by " + nameOf(place.machine));
    button.addEventListener("click", function() { open(place.machine, button); });
    return positioned(button, place.button, origin);
  }

  function printedBy(machine) {
    return printed[machine] || [];
  }

  function show(place, isNew) {
    var urls  = printedBy(place.machine);
    var group = layer.querySelector("[data-machine='" + place.machine + "']");
    group.replaceChildren();
    if (urls.length > 0) {
      group.append.apply(group, (place.box ? [boxOf(place, urls, isNew)] : []).concat([markOf(place, urls.length), buttonOf(place, urls.length)]));
    }
  }

  function groupOf(place) {
    var group = document.createElement("div");
    group.dataset.machine = place.machine;
    return group;
  }

  function placeSheets(asPlaced, from) {
    var now = JSON.stringify([asPlaced, from]);
    if (now === asked) {
      return;
    }
    asked  = now;
    places = asPlaced;
    origin = from;
    layer.replaceChildren.apply(layer, places.map(groupOf));
    places.forEach(function(place) { show(place, false); });
  }

  function showThoseOf(machine, isNew) {
    places.filter(function(place) { return place.machine === machine; }).forEach(function(place) { show(place, isNew); });
  }

  function add(machine, png) {
    printed[machine] = printedBy(machine).concat([URL.createObjectURL(new Blob([png], { type: "image/png" }))]);
    showThoseOf(machine, true);
  }

  function clear(machine) {
    printedBy(machine).forEach(function(url) { URL.revokeObjectURL(url); });
    printed[machine] = [];
    showThoseOf(machine, false);
  }

  return { place: placeSheets, add: add, clear: clear };
}
