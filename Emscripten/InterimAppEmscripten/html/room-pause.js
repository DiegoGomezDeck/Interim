function RoomPause(tile, sign, pauseOrResume) {
  var words    = tile.querySelector("span");
  var use      = tile.querySelector("use");
  var resuming = sign.querySelector("button");
  var paused   = false;

  function show() {
    words.textContent = paused ? "Resume" : "Pause";
    use.setAttribute("href", paused ? "#icon-resume" : "#icon-pause");
    sign.hidden       = !paused;
  }

  function toggle() {
    paused = !paused;
    show();
    pauseOrResume(paused);
  }

  function isPaused() {
    return paused;
  }

  function enable(isStarted) {
    tile.disabled     = !isStarted;
    resuming.disabled = !isStarted;
  }

  tile.addEventListener("click", toggle);
  resuming.addEventListener("click", toggle);
  return { isPaused: isPaused, enable: enable };
}
