function RoomLook(panel) {
  var root = document.documentElement;

  function nameTheChoice(choices) {
    choices.querySelector(".chosen").textContent = choices.querySelector("input:checked").getAttribute("aria-label");
  }

  function listenTo(choices, take) {
    choices.addEventListener("change", function(event) {
      take(event.target.value);
      nameTheChoice(choices);
    });
    nameTheChoice(choices);
  }

  listenTo(panel.querySelector("#roomAltos"), function() {});
  listenTo(panel.querySelector("#roomGrounds"), function(ground) { root.dataset.ground = ground; });
  listenTo(panel.querySelector("#roomBorders"), function(border) { root.dataset.border = border; });
}
