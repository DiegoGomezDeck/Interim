function PartsMotion(page) {
  var FOLD_MILLIS    = 250;
  var REDUCED_MOTION = window.matchMedia("(prefers-reduced-motion: reduce)");
  var KEEPS_BODIES   = CSS.supports("selector(::details-content)");

  var motions = new WeakMap();

  function isSeen() {
    return KEEPS_BODIES && !REDUCED_MOTION.matches;
  }

  function heightOf(part) {
    return part.getBoundingClientRect().height;
  }

  function sizedTo(height) {
    return "0 0 " + height + "px";
  }

  function stop(part) {
    (motions.get(part) || []).forEach(function(motion) { motion.cancel(); });
    motions.delete(part);
  }

  function move(part, before, after) {
    if (before !== after) {
      motions.set(part, [
        part.animate({ flex: [sizedTo(before), sizedTo(after)], boxSizing: ["border-box", "border-box"] }, { duration: FOLD_MILLIS, easing: "ease-in-out" }),
        part.animate({ contentVisibility: ["visible", "visible"] }, { duration: FOLD_MILLIS, pseudoElement: "::details-content" })
      ]);
    }
  }

  function foldOrUnfold(part) {
    var parts  = Array.from(part.parentElement.querySelectorAll(":scope > .part"));
    var before = parts.map(heightOf);
    parts.forEach(stop);
    part.open = !part.open;
    var after = parts.map(heightOf);
    parts.forEach(function(one, place) { move(one, before[place], after[place]); });
  }

  page.addEventListener("click", function(event) {
    var title = event.target.closest(".part > summary");
    if (title !== null && isSeen()) {
      event.preventDefault();
      foldOrUnfold(title.parentElement);
    }
  });
}
