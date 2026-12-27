function AltoTurns() {
  var NO_TURN = -1;
  var turns   = [];
  var current = 0;

  function take(told) {
    turns   = told;
    current = 0;
  }

  function goTo(turn) {
    current = turn;
  }

  function nextOf(machine) {
    var ofTheMachine = Array.from(turns.keys()).filter(function(turn) { return turns[turn].machine === machine; });
    var next         = ofTheMachine.find(function(turn) { return turn >= current; });
    return next === undefined ? ofTheMachine.concat(NO_TURN)[Math.max(0, ofTheMachine.length - 1)] : next;
  }

  function machineOf(turn) {
    return turns[turn].machine;
  }

  function nameOf(turn) {
    return "Turn " + (turn + 1) + " of " + turns.length;
  }

  function stepsOf(turn) {
    return turns[turn].steps;
  }

  return { NO_TURN: NO_TURN, take: take, goTo: goTo, nextOf: nextOf, machineOf: machineOf, nameOf: nameOf, stepsOf: stepsOf };
}
