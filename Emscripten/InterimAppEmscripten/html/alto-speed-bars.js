function AltoSpeedBars() {
  var BAR_PITCH = 3;
  var BAR_GAP   = 1;
  var MOST_BARS = 40;

  var element = part("speed");
  var bars    = part("bars");
  var average = part("average");
  var figure  = part("figure");
  var seconds = [];
  var fitting = MOST_BARS;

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

  function averageOf(shown) {
    return shown.reduce(function(sum, measured) { return sum + measured.height; }, 0) / shown.length;
  }

  function draw() {
    var shown = seconds.slice(Math.max(0, seconds.length - fitting));
    if (shown.length === 0) {
      bars.replaceChildren();
      return;
    }
    average.style.insetBlockEnd = percent(averageOf(shown));
    bars.replaceChildren.apply(bars, shown.map(barOf).concat([average]));
  }

  function fitIn(length) {
    fitting = Math.min(MOST_BARS, Math.max(0, Math.floor((length + BAR_GAP) / BAR_PITCH)));
    bars.style.inlineSize = Math.max(0, fitting * BAR_PITCH - BAR_GAP) + "px";
    element.classList.toggle("withoutBars", fitting === 0);
    draw();
  }

  function show(speed) {
    seconds = speed.bars;
    element.classList.remove("unmeasured");
    draw();
    figure.textContent = speed.figure;
    figure.classList.toggle("slow", speed.belowRealTime);
  }

  function clear() {
    seconds = [];
    element.classList.add("unmeasured");
    draw();
    figure.textContent = "";
  }

  element.append(bars, figure);
  clear();
  return { element: element, show: show, fitIn: fitIn, clear: clear };
}
