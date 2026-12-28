#include "AltoActivityChecks.hpp"

#include "App.hpp"

#include <regex>


const std::string AltoActivityChecks::READ_ACTIVITY   = R"js(() => {
  window.interimActivityOf = machine => {
    const card  = document.getElementById('altoCard' + machine);
    const text  = selector => { const shown = card.querySelector('.activity ' + selector); return shown === null ? null : shown.textContent; };
    const texts = selector => Array.from(card.querySelectorAll('.activity ' + selector)).map(shown => shown.textContent);
    const shares = Array.from(card.querySelectorAll('.activity [data-task-group]')).filter(group => group.querySelector('.share').textContent !== '0%');
    const width = shown => Math.round(shown.getBoundingClientRect().width * 100) / 100;
    const type  = card.querySelector('button.type');
    return {
      state:      text('.state'),
      bar:        shares.map(group => group.dataset.taskGroup + ' ' + group.querySelector('.bar span').style.width + ' ' + group.querySelector('.share').textContent),
      groups:     texts('[data-task-group] > .name'),
      barTitles:  shares.map(group => group.title),
      colours:    Array.from(new Set(shares.map(group => getComputedStyle(group.querySelector('.bar span')).backgroundColor))),
      drives:     texts('[data-drive] > .name'),
      lights:     texts('[data-drive] .light'),
      lit:        Array.from(card.querySelectorAll('.activity .light.lit')).map(light => (light.closest('[data-drive]') === null ? '' : light.closest('[data-drive]').dataset.drive + ' ') + light.dataset.light),
      places:     texts('[data-drive] .place'),
      heads:      texts('.heads'),
      ether:      text('.ether'),
      tasks:      texts('.task'),
      titles:     Array.from(card.querySelectorAll('.activity .task')).map(task => task.title),
      mpc:        text('.mpc'),
      pc:         text('.pc'),
      dac:        text('.dac'),
      details:    card.querySelector('.activity .details') !== null && card.querySelector('.activity .details').open,
      widths:     Array.from(card.querySelectorAll('.activity .place, .activity .cycles, .activity code, .activity .dac')).map(width),
      height:     card.getBoundingClientRect().height,
      commandTop: type === null ? null : type.getBoundingClientRect().top
    };
  };
})js";
const std::string AltoActivityChecks::RECORD_ACTIVITY = R"js(machine => {
  const seen  = { lit: {}, places: [], pcs: [], states: {}, tasks: {} };
  const watch = () => {
    const shown = window.interimActivityOf(machine);
    shown.lit.forEach(light => { seen.lit[light] = true; });
    shown.tasks.filter(task => !/\D0$/.test(task)).forEach(task => { seen.tasks[task.replace(/[\d,]+$/, '')] = true; });
    seen.states[shown.state] = true;
    if (!seen.places.includes(shown.heads[0])) {
      seen.places.push(shown.heads[0]);
    }
    if (!seen.pcs.includes(shown.pc)) {
      seen.pcs.push(shown.pc);
    }
    requestAnimationFrame(watch);
  };
  window.interimSeen = seen;
  watch();
})js";
const std::string AltoActivityChecks::TELL_ACTIVITIES = R"js(([machine, frames]) => frames.map(frame => {
  Module.onAltoActivity(machine, JSON.stringify(frame));
  return window.interimActivityOf(machine);
}))js";
const std::string AltoActivityChecks::IDLE_FRAME      = u8R"json({"halted":false,"groups":[{"name":"emulator","percent":100,"cycles":"1,000"},{"name":"display","percent":0,"cycles":"0"},{"name":"memory refresh","percent":0,"cycles":"0"},{"name":"disk","percent":0,"cycles":"0"},{"name":"Ethernet","percent":0,"cycles":"0"},{"name":"other","percent":0,"cycles":"0"}],"tasks":[{"name":"emulator","title":"emulator","group":"emulator","cycles":"1,000"}],"mpc":"0","pc":"0","pcMoving":false,"drives":[{"name":"DP0","read":false,"write":false,"seek":false,"place":["cylinder   0","head 0","sector  0"]},{"name":"DP1","read":false,"write":false,"seek":false,"place":["cylinder   0","head 1","sector  0"]}],"tridents":[],"dac":"0"})json";
const std::string AltoActivityChecks::BUSY_FRAME      = u8R"json({"halted":false,"groups":[{"name":"emulator","percent":50,"cycles":"50,000"},{"name":"display","percent":0,"cycles":"0"},{"name":"memory refresh","percent":0,"cycles":"0"},{"name":"disk","percent":38,"cycles":"37,690"},{"name":"Ethernet","percent":12,"cycles":"12,310"},{"name":"other","percent":0,"cycles":"0"}],"tasks":[{"name":"emulator","title":"emulator","group":"emulator","cycles":"50,000"},{"name":"KSEC","title":"Disk sector","group":"disk","cycles":"10,000"},{"name":"ETHER","title":"Ethernet","group":"Ethernet","cycles":"12,310"},{"name":"KWD","title":"Disk word","group":"disk","cycles":"27,690"}],"mpc":"1777","pc":"177777","pcMoving":true,"drives":[{"name":"DP0","read":true,"write":false,"seek":true,"place":["cylinder  87","head 1","sector  3"]},{"name":"DP1","read":false,"write":true,"seek":false,"place":["cylinder 202","head 0","sector 11"]}],"tridents":[],"dac":"13,000"})json";
const std::string AltoActivityChecks::HALTED_FRAME    = u8R"json({"halted":true,"groups":[{"name":"emulator","percent":0,"cycles":"0"},{"name":"display","percent":0,"cycles":"0"},{"name":"memory refresh","percent":0,"cycles":"0"},{"name":"disk","percent":0,"cycles":"0"},{"name":"Ethernet","percent":0,"cycles":"0"},{"name":"other","percent":0,"cycles":"0"}],"tasks":[{"name":"emulator","title":"emulator","group":"emulator","cycles":"0"}],"mpc":"17","pc":"5","pcMoving":false,"drives":[],"tridents":[],"dac":"0"})json";
const std::string AltoActivityChecks::TRIDENT_FRAME   = R"json({"halted":false,"groups":[{"name":"emulator","percent":0,"cycles":"0"},{"name":"display","percent":0,"cycles":"0"},{"name":"memory refresh","percent":0,"cycles":"0"},{"name":"disk","percent":0,"cycles":"0"},{"name":"Ethernet","percent":0,"cycles":"0"},{"name":"other","percent":0,"cycles":"0"}],"tasks":[],"mpc":"0","pc":"0","pcMoving":false,"drives":[{"name":"DP0","read":false,"write":false,"seek":false,"place":["loaded"]},{"name":"DP1","read":false,"write":false,"seek":false,"place":["no pack"]}],"tridents":[{"name":"Trident 0","read":false,"write":true},{"name":"Trident 2","read":true,"write":false}],"dac":"0"})json";

AltoActivityChecks::AltoActivityChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void AltoActivityChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCardShowsWhatTheHardwareOfItsAltoDoesWhileItBoots(report); });
  checks.add([this](Report& report) { testCardDrawsTheFramesOfItsAltoOnlyWhileItIsOpen(report); });
  checks.add([this](Report& report) { testCardShowsAFrameInFull(report); });
  checks.add([this](Report& report) { testCardKeepsItsPartsStillAsTheActivityChanges(report); });
  checks.add([this](Report& report) { testCardShowsTheTridentDrivesOfItsAlto(report); });
}

void AltoActivityChecks::testCardShowsWhatTheHardwareOfItsAltoDoesWhileItBoots(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto shows what its hardware does")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { READ_ACTIVITY, JSON() } });
  room.statusOnceSettled();
  room.page().click("#altoTitle1 .name");
  room.page().evaluate(RECORD_ACTIVITY, JSON(1));
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(BOOT_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON  seen   = room.page().evaluate("() => window.interimSeen");
  const JSON  shown  = room.page().evaluate("() => window.interimActivityOf(1)");
  const JSON& lit    = seen["lit"];
  bool        tasks  = true;
  bool        placed = false;
  for (const std::string& task : { "emulator", "KSEC", "MRT", "CURT", "DWT", "DHT", "DVT", "KWD" }) {
    tasks = tasks && seen["tasks"].has(task);
  }
  for (const JSON& place : seen["places"].items()) {
    placed = placed || std::regex_match(place.asString(), std::regex(u8"^cylinder (?:\u2007)*\\d+ · head [01] · sector (?:\u2007)*\\d+$"));
  }
  report.check("room: the card of xmsmall's Alto, not focused, shows while it boots that it runs, DP0 reading and seeking with the place of its heads, DP1 with no pack, its Nova PC moving and the tasks that run",
               seen["states"].has("Running") && lit.has("DP0 read") && lit.has("DP0 seek") && lit.has("moving") && !lit.has("DP1 read") && !lit.has("DP1 write") && !lit.has("DP1 seek") && placed && shown["places"][1] == JSON("no pack") && seen["pcs"].size() > 1 && tasks, seen.stringify());
  room.saveThePage(_tests.build().output("room-activity.png"));
  room.checkNoPageErrors(report);
}

void AltoActivityChecks::testCardDrawsTheFramesOfItsAltoOnlyWhileItIsOpen(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a card draws the frames of its Alto only while it is open")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { READ_ACTIVITY, JSON() } });
  room.statusOnceSettled();
  const JSON closed = told(room, 1, "[" + BUSY_FRAME + "]");
  report.check("room: a closed card draws nothing of its Alto's activity", closed[0]["state"] == JSON("Idle") && closed[0]["bar"].size() == 0, closed.stringify());
  const JSON opened = room.page().evaluate("frame => { Module.onAltoActivity(1, JSON.stringify(frame)); document.querySelector('#altoTitle1 .name').click(); return window.interimActivityOf(1); }", JSON::parse(HALTED_FRAME));
  report.check("room: a card that opens shows the last frame of its Alto, so one that halted says Halted", opened["state"] == JSON("Halted") && opened["mpc"] == JSON("17") && opened["pc"] == JSON("5"), opened.stringify());
  const JSON other = room.page().evaluate("([frame, idle]) => { Module.onAltoActivity(1, JSON.stringify(idle)); Module.onAltoActivity(0, JSON.stringify(frame)); return window.interimActivityOf(1); }",
                                          JSON::parse("[" + BUSY_FRAME + "," + IDLE_FRAME + "]"));
  report.check("room: a card shows the activity of its own Alto, not that of another", other["ether"] == JSON("0") && other["lit"].size() == 0, other.stringify());
  room.checkNoPageErrors(report);
}

void AltoActivityChecks::testCardShowsAFrameInFull(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto shows a frame of its activity in full")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { READ_ACTIVITY, JSON() } });
  room.statusOnceSettled();
  room.page().click("#altoTitle1 .name");
  const JSON frames = told(room, 1, "[" + BUSY_FRAME + "," + IDLE_FRAME + "]");
  const JSON shown  = frames[0];
  const JSON idle   = frames[1];
  report.check("room: a card has a light blue bar for each group of tasks, as wide as its share of the frame, which is written beside it, with its cycles on hover",
               shown["bar"].stringify() == R"(["emulator 50% 50%","disk 38% 38%","Ethernet 12% 12%"])" && shown["barTitles"].stringify() == R"(["50,000 cycles, 50%","37,690 cycles, 38%","12,310 cycles, 12%"])" && shown["groups"].stringify() == R"(["emulator","display","memory refresh","disk","Ethernet","other"])" && shown["colours"].stringify() == R"json(["rgb(138, 180, 255)"])json", shown.stringify());
  report.check("room: a card shows the lights and the cylinder of DP0 and DP1, and the cycles of the Ethernet task",
               shown["drives"].stringify() == R"(["DP0","DP1"])" && shown["lights"].stringify() == R"(["read","write","seek","read","write","seek"])" && shown["lit"].stringify() == R"(["DP0 read","DP0 seek","DP1 write","moving"])" &&
                 shown["places"].stringify() == JSON::parse(u8R"(["cylinder  87","cylinder 202"])").stringify() && shown["ether"] == JSON("12,310"), shown.stringify());
  report.check("room: the details of a card, closed at first, show the cycles of each task, its title and group on hover, the emulator's MPC, the Nova PC, the whole place of the heads and the DAC's samples",
               shown["details"] == JSON(false) && shown["tasks"][0] == JSON("emulator50,000") && shown["titles"][0] == JSON("emulator task (emulator)") && shown["mpc"] == JSON("1777") && shown["pc"] == JSON("177777") &&
                 shown["heads"].stringify() == JSON::parse(u8R"(["cylinder  87 · head 1 · sector  3","cylinder 202 · head 0 · sector 11"])").stringify() && shown["dac"] == JSON("13,000"), shown.stringify());
  report.check("room: a card shows no cycles of the tasks that a frame does not name, nor of the groups that did not run", idle["bar"].stringify() == R"(["emulator 100% 100%"])" && idle["tasks"][1] == JSON("KSEC0") && idle["ether"] == JSON("0"), idle.stringify());
  room.checkNoPageErrors(report);
}

void AltoActivityChecks::testCardKeepsItsPartsStillAsTheActivityChanges(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the parts of a card stay still as its activity changes")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { READ_ACTIVITY, JSON() } });
  room.statusOnceSettled();
  room.page().click("#altoTitle1 .name");
  const JSON folded = told(room, 1, "[" + IDLE_FRAME + "," + BUSY_FRAME + "," + IDLE_FRAME + "]");
  report.check("room: the commands of a card stay where they are, and the card as high as it is, as its activity changes",
               !folded[0]["commandTop"].isNull() && folded[0]["commandTop"] == folded[1]["commandTop"] && folded[0]["height"] == folded[1]["height"], folded.stringify());
  room.page().click("#altoCard1 .activity .details > summary");
  const JSON open = told(room, 1, "[" + BUSY_FRAME + "," + IDLE_FRAME + "," + BUSY_FRAME + "]");
  report.check("room: the numbers and places in the details of a card keep their widths as they change", open[1]["details"] == JSON(true) && open[1]["widths"].size() > 0 && open[1]["widths"] == open[2]["widths"], open.stringify());
  room.saveThePage(_tests.build().output("room-activity-details.png"));
  room.checkNoPageErrors(report);
}

void AltoActivityChecks::testCardShowsTheTridentDrivesOfItsAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto shows its Trident drives")) {
    return;
  }
  const JSON tridents = JSON::parse(R"json({"machines":[{"label":"No Trident","drive0":"contralto2/Disks/xmsmall.dsk"},
                                            {"label":"Two Tridents","drive0":"contralto2/Disks/xmsmall.dsk","trident0":"blank T-80","trident2":"blank T-80"}]})json");
  const Room room(_tests, "?room=rooms/tridents.json", { { "**/rooms/tridents.json", App::servedRun(tridents) } }, { { READ_ACTIVITY, JSON() } });
  room.statusOnceSettled();
  const JSON before = room.page().evaluate("() => [0, 1].map(machine => window.interimActivityOf(machine).drives)");
  room.page().click("#altoTitle1 .name");
  const JSON shown = told(room, 1, "[" + BUSY_FRAME + "," + TRIDENT_FRAME + "]")[1];
  report.check("room: a card has, before its Alto runs, a row for each Trident drive that holds a pack, and lights its reads and writes",
               before.stringify() == R"([["DP0","DP1"],["DP0","DP1","Trident 0","Trident 2"]])" && shown["lit"].stringify() == R"(["Trident 0 write","Trident 2 read"])", JSON::object({ { "before", before }, { "shown", shown } }).stringify());
  room.checkNoPageErrors(report);
}

JSON AltoActivityChecks::told(const Room& room, int machine, const std::string& frames) {
  return room.page().evaluate(TELL_ACTIVITIES, JSON::array({ machine, JSON::parse(frames) }));
}
