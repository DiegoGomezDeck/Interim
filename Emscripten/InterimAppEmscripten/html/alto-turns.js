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
    return Module.helpTurnOf(turns.map(function(turn) { return turn.machine; }), machine, current);
  }

  function machineOf(turn) {
    return turns[turn].machine;
  }

  function titleOf(turn) {
    return turns[turn].title;
  }

  function stepsOf(turn) {
    return turns[turn].steps;
  }

  return { NO_TURN: NO_TURN, take: take, goTo: goTo, nextOf: nextOf, machineOf: machineOf, titleOf: titleOf, stepsOf: stepsOf };
}
