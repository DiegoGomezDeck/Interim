var FRAME_BUFFERS  = 2;
var PLAIN_SCRIPT   = "InterimAppEmscripten.js";
var THREADS_SCRIPT = "InterimAppEmscriptenThreads.js";

var frameBuffers = {};
var waiting      = [];
var ready        = false;

function startLane(message) {
  if (message.snapshot) {
    return Module.startLaneFromSnapshot(message.promFolder, message.url, message.text, message.lane, message.focused, message.snapshot);
  }
  return Module.startLane(message.promFolder, message.url, message.text, message.lane, message.focused, message.drives);
}

function start(message) {
  Module.FS.mkdirTree(message.promFolder);
  message.proms.forEach(function(prom) { writeFile(prom.path, prom.buffer); });
  var failure = withFiles(message.packs, function() { return startLane(message); });
  if (failure === "" && message.paused) {
    Module.lanePause();
  }
  postMessage(failure === "" ? { kind: "started" } : { kind: "failure", text: failure });
}

function answer(message, bytes) {
  postMessage({ kind: message.kind, machine: message.machine, unit: message.unit, bytes: bytes }, [bytes.buffer]);
}

function changePack(message) {
  var problem = withFiles([message.pack], function() { return Module.laneChangePack(message.machine, message.unit, message.pack.path); });
  postMessage({ kind: "packChanged", machine: message.machine, unit: message.unit, label: message.label, problem: problem });
}

function freeBuffersOf(machine) {
  if (!frameBuffers[machine]) {
    frameBuffers[machine] = { free: [], made: 0 };
  }
  return frameBuffers[machine];
}

function takeSnapshot() {
  var taken = Module.laneSnapshot();
  postMessage(Object.assign({ kind: "snapshot" }, taken), taken.bytes ? [taken.bytes.buffer] : []);
}

var HANDLERS = {
  start: start,
  frame: function(message) { freeBuffersOf(message.machine).free.push(message.buffer); },
  focus: function(message) { Module.laneFocus(message.machine); },
  pause: function() { Module.lanePause(); },
  resume: function() { Module.laneResume(); },
  powerOff: function(message) { Module.lanePowerOff(message.machine); },
  powerOn: function(message) { Module.lanePowerOn(message.machine); },
  keyDown: function(message) { Module.laneKeyDown(message.code); },
  keyUp: function(message) { Module.laneKeyUp(message.code); },
  mouseDown: function(message) { Module.laneMouseDown(message.button, message.optionKey); },
  mouseUp: function(message) { Module.laneMouseUp(message.button); },
  mouseMoved: function(message) { Module.laneMouseMoved(message.dx, message.dy); },
  releaseAll: function() { Module.laneReleaseAll(); },
  touchBegan: function(message) { Module.laneTouchBegan(message.finger, message.x, message.y, message.millis); },
  touchMoved: function(message) { Module.laneTouchMoved(message.finger, message.x, message.y, message.millis); },
  touchEnded: function(message) { Module.laneTouchEnded(message.finger, message.millis); },
  touchCancelled: function(message) { Module.laneTouchCancelled(message.finger); },
  paste: function(message) { Module.lanePaste(message.text); },
  snapshot: takeSnapshot,
  changePack: changePack,
  pack: function(message) { answer(message, Module.lanePackImage(message.machine, message.unit)); },
  printedPagesPDF: function(message) { answer(message, Module.lanePrintedPagesPDF(message.machine)); }
};

function handle(message) {
  if (message.modifiers) {
    Module.laneModifiersSeen(message.modifiers.shiftKey, message.modifiers.ctrlKey);
  }
  HANDLERS[message.kind](message);
}

function loadTheWasmWithThreads() {
  Module.mainScriptUrlOrBlob = THREADS_SCRIPT;
  try {
    importScripts(THREADS_SCRIPT);
  }
  catch (noSharedMemory) {
    importScripts(PLAIN_SCRIPT);
  }
}

onmessage = function(event) {
  if (ready) {
    handle(event.data);
  }
  else {
    waiting.push(event.data);
  }
};

var Module = {
  onRuntimeInitialized: function() {
    ready = true;
    waiting.forEach(handle);
    waiting = [];
  },
  takeAltoFrameBuffer: function(machine, bytes) {
    var buffers = freeBuffersOf(machine);
    if (buffers.free.length > 0) {
      return buffers.free.pop();
    }
    if (buffers.made < FRAME_BUFFERS) {
      buffers.made += 1;
      return new ArrayBuffer(bytes);
    }
    return null;
  },
  onAltoFrame: function(machine, buffer, width, height) {
    postMessage({ kind: "frame", machine: machine, buffer: buffer, width: width, height: height }, [buffer]);
  },
  onAltoCycles: function(machine, cycles) {
    postMessage({ kind: "cycles", machine: machine, cycles: cycles });
  },
  onAltoSpeed: function(machine, text, belowRealTime, cycles, millis) {
    postMessage({ kind: "speed", machine: machine, text: text, belowRealTime: belowRealTime, cycles: cycles, millis: millis });
  },
  onAltoSpeedBars: function(machine, speed) {
    postMessage({ kind: "speedBars", machine: machine, speed: speed });
  },
  onAltoActivity: function(machine, json) {
    postMessage({ kind: "activity", machine: machine, json: json });
  },
  onAltoLights: function(machine, lights) {
    postMessage({ kind: "lights", machine: machine, lights: lights });
  },
  onAltoTyping: function(machine, work) {
    postMessage({ kind: "typing", machine: machine, work: work });
  },
  onAltoPower: function(machine, isOff) {
    postMessage({ kind: "power", machine: machine, isOff: isOff });
  },
  onAltoHalted: function(machine, reason, cycles) {
    postMessage({ kind: "halted", machine: machine, reason: reason, cycles: cycles });
  },
  onAltoPagePrinted: function(machine, pages, png) {
    postMessage({ kind: "pagePrinted", machine: machine, pages: pages, png: png }, [png.buffer]);
  },
  onAltoSound: function(machine, cycles, samples) {
    postMessage({ kind: "sound", machine: machine, cycles: cycles, samples: samples }, [cycles.buffer, samples.buffer]);
  },
  onAltoNoises: function(machine, cycles, noises, sizes) {
    postMessage({ kind: "noises", machine: machine, cycles: cycles, noises: noises, sizes: sizes }, [cycles.buffer, noises.buffer, sizes.buffer]);
  }
};

importScripts("module-files.js");

if (self.name === "threads") {
  loadTheWasmWithThreads();
}
else {
  importScripts(PLAIN_SCRIPT);
}
