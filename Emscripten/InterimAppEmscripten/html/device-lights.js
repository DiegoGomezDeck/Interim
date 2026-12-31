function DeviceLights(layer) {
  var SVG        = "http://www.w3.org/2000/svg";
  var WAVES      = 3;
  var WAVE_LASTS = 1.25;
  var HALO       = 2;
  var HALO_GLOW  = 0.38;
  var EDGE       = 0.25;
  var placed     = "[]";
  var lamps      = [];
  var shown      = [];

  function made(name, values, children) {
    var element = document.createElementNS(SVG, name);
    Object.keys(values).forEach(function(value) { element.setAttribute(value, values[value]); });
    element.append.apply(element, children || []);
    return element;
  }

  function colorOf(color) {
    return "#" + color.toString(16).padStart(6, "0");
  }

  function coverOf(rect, origin) {
    return made("rect", { x: rect.x - origin.x, y: rect.y - origin.y, width: rect.width, height: rect.height, fill: "#000" });
  }

  function waveOf(waves, origin, index) {
    var wave = made("circle", { "class": "wave", cx: waves.x - origin.x, cy: waves.y - origin.y, r: waves.farthest, "stroke-width": waves.line });
    wave.style.setProperty("--start", waves.nearest / waves.farthest);
    wave.style.animationDelay = -index * WAVE_LASTS / WAVES + "s";
    return wave;
  }

  function wavesOf(light, origin) {
    var reach = light.waves.farthest + light.waves.line;
    var whole = { x: light.waves.x - origin.x - reach, y: light.waves.y - origin.y - reach, width: 2 * reach, height: 2 * reach };
    var name  = layer.id + "Covers" + light.machine + "_" + light.light;
    var open  = made("rect", Object.assign({ fill: "#fff" }, whole));
    var mask  = made("mask", Object.assign({ id: name, maskUnits: "userSpaceOnUse" }, whole), [open].concat(light.waves.covers.map(function(cover) { return coverOf(cover, origin); })));
    var rings = Array.from({ length: WAVES }, function(_, index) { return waveOf(light.waves, origin, index); });
    return made("g", { "class": "waves" }, [mask, made("g", { mask: "url(#" + name + ")" }, rings)]);
  }

  function lampOf(light, origin) {
    var radius = light.lamp.width / 2;
    var edge   = radius * EDGE;
    var centre = { cx: light.lamp.x - origin.x + radius, cy: light.lamp.y - origin.y + radius };
    return [
      made("circle", Object.assign({ "class": "halo", r: radius * HALO }, centre)),
      made("circle", Object.assign({ "class": "lamp", r: radius - edge / 2, "stroke-width": edge }, centre)),
      made("circle", Object.assign({ "class": "glow", r: radius - edge }, centre))
    ];
  }

  function groupOf(light, origin) {
    return made("g", { "data-machine": light.machine, "data-light": light.light }, (light.waves ? [wavesOf(light, origin)] : []).concat(lampOf(light, origin)));
  }

  function showLamp(lamp) {
    var state = (shown[lamp.light.machine] || [])[lamp.light.light];
    var isOn  = Boolean(state && state.isOn);
    lamp.group.classList.toggle("on", isOn);
    if (!isOn) {
      return;
    }
    var color = colorOf(state.color);
    lamp.group.querySelector(".halo").setAttribute("fill", color);
    lamp.group.querySelector(".halo").setAttribute("fill-opacity", HALO_GLOW * state.brightness);
    lamp.group.querySelector(".glow").setAttribute("fill", color);
    lamp.group.querySelector(".glow").setAttribute("fill-opacity", state.brightness);
    lamp.group.querySelectorAll(".wave").forEach(function(wave) { wave.setAttribute("stroke", color); });
  }

  function place(lights, origin) {
    var asked = JSON.stringify([lights, origin]);
    if (asked === placed) {
      return;
    }
    placed = asked;
    lamps  = lights.map(function(light) { return { light: light, group: groupOf(light, origin) }; });
    layer.replaceChildren.apply(layer, lamps.map(function(lamp) { return lamp.group; }));
    lamps.forEach(showLamp);
  }

  function show(machine, states) {
    shown[machine] = states;
    lamps.filter(function(lamp) { return lamp.light.machine === machine; }).forEach(showLamp);
  }

  return { place: place, show: show };
}
