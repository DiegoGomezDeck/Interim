function AltosOnly(page, button, leaving, takeFromTheAlto, moveTheRoom) {
  var RETURN = "Enter";
  var on     = false;
  var hiding = 0;

  function show(shown) {
    on = shown;
    page.classList.toggle("altosOnly", on);
    clearTimeout(hiding);
    leaving.hidden = !on;
    moveTheRoom();
  }

  function enter() {
    var texts = Module.altosOnly();
    leaving.textContent = texts.howToLeave;
    show(true);
    hiding = setTimeout(function() { leaving.hidden = true; }, texts.noticeMillis);
  }

  function leave() {
    show(false);
  }

  function leaveHeld(event) {
    if (event.changedTouches) {
      takeFromTheAlto(Array.from(event.changedTouches), event.timeStamp);
    }
    leave();
  }

  function toggleWithTheKeyboard(event) {
    if (event.metaKey && event.key === RETURN && !button.disabled) {
      event.preventDefault();
      event.stopPropagation();
      if (on) {
        leave();
      }
      else {
        enter();
      }
    }
  }

  function isOn() {
    return on;
  }

  button.addEventListener("click", enter);
  window.addEventListener("keydown", toggleWithTheKeyboard, true);
  HoldStill(page, isOn, function(element) { return element.closest("#roomScreens > canvas") !== null; }, leaveHeld);
  return { isOn: isOn };
}
