function AltoSpeedBars() {
  var element = part("speed");
  var bars    = part("bars");
  var average = part("average");
  var figure  = part("figure");

  function part(className) {
    var made       = document.createElement("span");
    made.className = className;
    return made;
  }

  function percent(height) {
    return height * 100 + "%";
  }

  function barOf(measured) {
    var bar             = part("bar");
    bar.style.blockSize = percent(measured.height);
    bar.classList.toggle("slow", measured.belowRealTime);
    return bar;
  }

  function show(speed) {
    average.style.insetBlockEnd = percent(speed.average);
    bars.replaceChildren.apply(bars, speed.bars.map(barOf).concat([average]));
    figure.textContent = speed.figure;
    figure.classList.toggle("slow", speed.belowRealTime);
  }

  function clear() {
    bars.replaceChildren();
    figure.textContent = "";
  }

  element.append(bars, figure);
  return { element: element, show: show, clear: clear };
}
