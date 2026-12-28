function RoomPinch(screens, moveTheRoom, takeFromTheAlto) {
  var REACH         = 16;
  var touched       = false;
  var pinching      = false;
  var pinchDistance = null;

  function fingersOnTheRoom(event) {
    return Array.from(event.touches).filter(function(touch) { return screens.contains(touch.target); });
  }

  function pinchOf(fingers) {
    var first  = fingers[0];
    var second = fingers[1];
    return { x: (first.clientX + second.clientX) / 2, y: (first.clientY + second.clientY) / 2, distance: Math.hypot(first.clientX - second.clientX, first.clientY - second.clientY) };
  }

  function pinchTheRoom(scale, x, y) {
    if (Module.pinchRoom(scale, x, y)) {
      moveTheRoom();
    }
  }

  function watchForAPinch(event) {
    var fingers = fingersOnTheRoom(event);
    touched = true;
    if (pinching) {
      return;
    }
    pinchDistance = null;
    if (fingers.length === 2) {
      event.preventDefault();
      pinchDistance = pinchOf(fingers).distance;
    }
  }

  function isAPinch(pinch) {
    return pinchDistance !== null && Math.abs(pinch.distance - pinchDistance) >= REACH;
  }

  function beginThePinch(fingers, millis) {
    pinching = true;
    takeFromTheAlto(fingers, millis);
    Module.beginRoomPinch();
  }

  function moveThePinch(event) {
    var fingers = fingersOnTheRoom(event);
    if (fingers.length !== 2) {
      return;
    }
    var pinch = pinchOf(fingers);
    event.preventDefault();
    if (!pinching && isAPinch(pinch)) {
      beginThePinch(fingers, event.timeStamp);
    }
    if (pinching) {
      pinchTheRoom(pinch.distance / pinchDistance, pinch.x, pinch.y);
    }
  }

  function endThePinch(event) {
    if (pinching) {
      event.preventDefault();
    }
    touched  = fingersOnTheRoom(event).length > 0;
    pinching = pinching && touched;
  }

  function pinchOnTheTrackpad(event) {
    if (event.ctrlKey) {
      event.preventDefault();
      if (Module.turnRoomWheel(event.deltaY, event.timeStamp, event.clientX, event.clientY)) {
        moveTheRoom();
      }
    }
  }

  function beginTheGesture(event) {
    event.preventDefault();
    if (!touched) {
      Module.beginRoomPinch();
    }
  }

  function moveTheGesture(event) {
    event.preventDefault();
    if (!touched) {
      pinchTheRoom(event.scale, event.clientX, event.clientY);
    }
  }

  function isPinching() {
    return pinching;
  }

  function listen() {
    screens.addEventListener("touchstart", watchForAPinch, { capture: true, passive: false });
    screens.addEventListener("touchmove", moveThePinch, { capture: true, passive: false });
    screens.addEventListener("touchend", endThePinch, { passive: false });
    screens.addEventListener("touchcancel", endThePinch);
    screens.addEventListener("wheel", pinchOnTheTrackpad, { passive: false });
    screens.addEventListener("gesturestart", beginTheGesture);
    screens.addEventListener("gesturechange", moveTheGesture);
  }

  return { isPinching: isPinching, listen: listen };
}
