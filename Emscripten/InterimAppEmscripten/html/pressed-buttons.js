function PressedLook(button) {
  var SHORTEST_LOOK_MILLIS = 200;

  var waiting = 0;
  var began   = null;

  function after(millis, change) {
    clearTimeout(waiting);
    waiting = setTimeout(change, millis);
  }

  function show() {
    clearTimeout(waiting);
    button.classList.add("pressed");
    began = performance.now();
  }

  function hide() {
    clearTimeout(waiting);
    began = null;
    button.classList.remove("pressed");
  }

  function press(doubtMillis) {
    if (doubtMillis === 0 || began !== null) {
      show();
    }
    else {
      after(doubtMillis, show);
    }
  }

  function release() {
    if (began === null) {
      show();
    }
    after(Math.max(0, Math.ceil(began + SHORTEST_LOOK_MILLIS - performance.now())), hide);
  }

  return { press: press, release: release, cancel: hide };
}

(function() {
  var BUTTONS             = "button, .button, .story, summary, .cards > li, .look label, .encyclopedia a.demo";
  var SCROLL_DOUBT_MILLIS = 80;
  var NO_DOUBT            = 0;

  var looks = new WeakMap();
  var held  = new Map();

  function lookAt(event) {
    var button = event.target.closest(BUTTONS);
    if (button === null || button.disabled) {
      return null;
    }
    if (!looks.has(button)) {
      looks.set(button, PressedLook(button));
    }
    return looks.get(button);
  }

  function press(event) {
    var look = event.button === 0 ? lookAt(event) : null;
    if (look !== null) {
      held.set(event.pointerId, look);
      look.press(event.pointerType === "touch" ? SCROLL_DOUBT_MILLIS : NO_DOUBT);
    }
  }

  function endWith(ending) {
    return function(event) {
      if (held.has(event.pointerId)) {
        held.get(event.pointerId)[ending]();
        held.delete(event.pointerId);
      }
    };
  }

  function showAPressWithNoPointer(event) {
    var look = event.detail === 0 ? lookAt(event) : null;
    if (look !== null) {
      look.press(NO_DOUBT);
      look.release();
    }
  }

  document.addEventListener("pointerdown", press, true);
  document.addEventListener("pointerup", endWith("release"), true);
  document.addEventListener("pointercancel", endWith("cancel"), true);
  document.addEventListener("click", showAPressWithNoPointer, true);
})();
