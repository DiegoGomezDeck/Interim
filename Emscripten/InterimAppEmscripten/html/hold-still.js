function HoldStill(element, isWatching, isOnTheBackground, held) {
  var waiting = 0;
  var start   = null;

  function stop() {
    clearTimeout(waiting);
    start = null;
  }

  function wait(point, event) {
    stop();
    start   = { x: point.clientX, y: point.clientY };
    waiting = setTimeout(function() {
      stop();
      held(event);
    }, Module.roomButton().holdMillis);
  }

  function watchTheFinger(event) {
    if (!isWatching() || event.touches.length !== 1) {
      stop();
      return;
    }
    wait(event.touches[0], event);
  }

  function watchTheMouse(event) {
    if (isWatching() && isOnTheBackground(event.target)) {
      event.stopPropagation();
      event.preventDefault();
      wait(event, event);
    }
  }

  function stopWhenItMoves(point) {
    if (start !== null && !Module.isStill(start.x, start.y, point.clientX, point.clientY)) {
      stop();
    }
  }

  element.addEventListener("touchstart", watchTheFinger, { capture: true, passive: true });
  element.addEventListener("touchmove", function(event) { stopWhenItMoves(event.touches[0]); }, { capture: true, passive: true });
  element.addEventListener("touchend", stop, true);
  element.addEventListener("touchcancel", stop, true);
  element.addEventListener("mousedown", watchTheMouse, true);
  element.addEventListener("mousemove", stopWhenItMoves, true);
  window.addEventListener("mouseup", stop, true);
}
