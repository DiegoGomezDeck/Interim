#include "doctest.h"

#include "BootKeyNames.hpp"
#include "QuotedNames.hpp"
#include "Run.hpp"
#include "RunJSON.hpp"
#include "RunTopic.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static const std::string SMALLTALK_80 = "{\"name\": \"Smalltalk-80 (maststlk)\", \"description\": \"Smalltalk-80 (needs the 3K control RAM)\", "
                                        "\"help\": \"At the Executive type: `altost80 altost80feb8.im`\", \"screenshot\": \"screenshots/st80-maststlk.png\", "
                                        "\"system\": \"Alto II XM\", \"controlRAM\": \"3K\", \"drive0\": \"disks/diablo/good/maststlk.dsk\", \"drive1\": \"disks/diablo/good/st80src.dsk\"}";
static const std::string BARE_RUN     = "{\"drive0\": null}";

TEST_CASE("RunJSON reads each field of a run, as runs/st80-maststlk.json names them") {
  const Run run = RunJSON::read("st80-maststlk.json", SMALLTALK_80);
  CHECK(run.file() == "st80-maststlk.json");
  CHECK(run.name() == "Smalltalk-80 (maststlk)");
  CHECK(run.description() == "Smalltalk-80 (needs the 3K control RAM)");
  CHECK(run.help() == "At the Executive type: `altost80 altost80feb8.im`");
  CHECK(run.screenshot() == "screenshots/st80-maststlk.png");
  CHECK(run.systemName() == "Alto II XM");
  CHECK(run.controlRAM() == "3K");
  CHECK(run.drive0() == "disks/diablo/good/maststlk.dsk");
  CHECK(run.drive1() == "disks/diablo/good/st80src.dsk");
}

TEST_CASE("RunJSON gives a run the web's defaults: the Alto II XM, the 1K control RAM, no text, no screenshot, no pack in drive 1") {
  const Run run = RunJSON::read("bare.json", BARE_RUN);
  CHECK(run.systemName() == "Alto II XM");
  CHECK(run.controlRAM() == "1K");
  CHECK(run.description().empty());
  CHECK(run.help().empty());
  CHECK_FALSE(run.hasScreenshot());
  CHECK_FALSE(run.hasDrive1());
}

TEST_CASE("RunJSON reads whether a run is featured, one the launchers show before the user asks for all") {
  CHECK(RunJSON::read("games.json", "{\"featured\": true, \"drive0\": null}").featured());
  CHECK_FALSE(RunJSON::read("games.json", "{\"featured\": false, \"drive0\": null}").featured());
}

TEST_CASE("RunJSON reads a run that does not say featured as not featured") {
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).featured());
}

TEST_CASE("RunJSON refuses a featured that is not true or false") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"featured\": \"yes\", \"drive0\": null}"),
                       "the run x.json says featured \"yes\": it is true or false", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"featured\": \"true\", \"drive0\": null}"),
                       "the run x.json says featured \"true\": it is true or false", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"featured\": null, \"drive0\": null}"),
                       "the run x.json says featured null: it is true or false", std::invalid_argument);
}

TEST_CASE("RunJSON reads \"printer\": \"dover\" as a run whose Alto has an Orbit board, a TTL ROS adapter and a Dover engine; runs without it, or with null, have none") {
  CHECK(RunJSON::read("spruce-print.json", "{\"printer\": \"dover\", \"drive0\": null}").printsOnDover());
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).printsOnDover());
  CHECK_FALSE(RunJSON::read("bare.json", "{\"printer\": null, \"drive0\": null}").printsOnDover());
}

TEST_CASE("RunJSON refuses a printer other than the Dover") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"printer\": \"sprint\", \"drive0\": null}"),
                       "the run x.json says printer \"sprint\": it is \"dover\" or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"printer\": true, \"drive0\": null}"),
                       "the run x.json says printer true: it is \"dover\" or null", std::invalid_argument);
}

TEST_CASE("RunJSON reads \"utilityPort\": \"loudspeaker\" as a run whose Alto has a loudspeaker plugged into its utility port; runs without it, or with null, have nothing there") {
  CHECK(RunJSON::read("games.json", "{\"utilityPort\": \"loudspeaker\", \"drive0\": null}").hasLoudspeaker());
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).hasLoudspeaker());
  CHECK_FALSE(RunJSON::read("bare.json", "{\"utilityPort\": null, \"drive0\": null}").hasLoudspeaker());
}

TEST_CASE("RunJSON reads \"utilityPort\": \"hytype\" as a run whose Alto has a HyType printer plugged into its utility port, and so no loudspeaker; a run with it, or with a Dover, prints") {
  const Run hyType = RunJSON::read("gypsy.json", "{\"utilityPort\": \"hytype\", \"drive0\": null}");
  CHECK(hyType.printsOnHyType());
  CHECK_FALSE(hyType.hasLoudspeaker());
  CHECK(hyType.prints());
  CHECK_FALSE(RunJSON::read("games.json", "{\"utilityPort\": \"loudspeaker\", \"drive0\": null}").printsOnHyType());
  CHECK_FALSE(RunJSON::read("games.json", "{\"utilityPort\": \"loudspeaker\", \"drive0\": null}").prints());
  CHECK(RunJSON::read("spruce-print.json", "{\"printer\": \"dover\", \"drive0\": null}").prints());
}

TEST_CASE("Run leaves the last sheet printed on top with a Dover, whose first page printed is not at the top of its stack (Spruce manual, Printer parameters), and not with a HyType") {
  CHECK(RunJSON::read("spruce-print.json", "{\"printer\": \"dover\", \"drive0\": null}").lastSheetOnTop());
  CHECK_FALSE(RunJSON::read("gypsy.json", "{\"utilityPort\": \"hytype\", \"drive0\": null}").lastSheetOnTop());
}

TEST_CASE("RunJSON refuses a device other than the loudspeaker and the HyType printer in the utility port") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"utilityPort\": \"diablo\", \"drive0\": null}"),
                       "the run x.json says utilityPort \"diablo\": it is \"loudspeaker\", \"hytype\" or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"utilityPort\": true, \"drive0\": null}"),
                       "the run x.json says utilityPort true: it is \"loudspeaker\", \"hytype\" or null", std::invalid_argument);
}

TEST_CASE("RunJSON reads \"playsAudioDAC\": true as a run whose Alto has an audio DAC, which its programs play through; runs without it, or with false, have none") {
  CHECK(RunJSON::read("music.json", "{\"playsAudioDAC\": true, \"drive0\": null}").playsAudioDAC());
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).playsAudioDAC());
  CHECK_FALSE(RunJSON::read("bare.json", "{\"playsAudioDAC\": false, \"drive0\": null}").playsAudioDAC());
}

TEST_CASE("RunJSON reads the topics of a run; a run without them, or with an empty list, has none") {
  CHECK(RunJSON::read("st76.json", "{\"topics\": [\"smalltalk\", \"programming\"], \"drive0\": null}").topics() == std::vector<std::string>{"smalltalk", "programming"});
  CHECK(RunJSON::read("bare.json", BARE_RUN).topics().empty());
  CHECK(RunJSON::read("bare.json", "{\"topics\": [], \"drive0\": null}").topics().empty());
}

TEST_CASE("RunJSON refuses topics that are not a list of the names of RunTopic") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"topics\": [\"games\", \"chess\"], \"drive0\": null}"),
                       ("the run x.json has the topic \"chess\": a topic is " + RunTopic::namesQuoted()).c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"topics\": \"games\", \"drive0\": null}"),
                       "the run x.json says topics \"games\": it is a list of topics", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"topics\": [{}], \"drive0\": null}"),
                       "the run x.json says topics a list: it is a list of topics", std::invalid_argument);
}

TEST_CASE("RunJSON reads a run whose Alto has an audio DAC, or a loudspeaker in its utility port, as one that has sound, and any other as one that has none") {
  CHECK(RunJSON::read("music.json", "{\"playsAudioDAC\": true, \"drive0\": null}").hasSound());
  CHECK(RunJSON::read("games.json", "{\"utilityPort\": \"loudspeaker\", \"drive0\": null}").hasSound());
  CHECK_FALSE(RunJSON::read("gypsy.json", "{\"utilityPort\": \"hytype\", \"drive0\": null}").hasSound());
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).hasSound());
}

TEST_CASE("RunJSON refuses a playsAudioDAC other than true or false") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"playsAudioDAC\": \"loud\", \"drive0\": null}"),
                       "the run x.json says playsAudioDAC \"loud\": it is true or false", std::invalid_argument);
}

TEST_CASE("RunJSON reads the Ethernet host address of a run's Alto in octal, as the manual writes it") {
  CHECK(RunJSON::read("ftp-server.json", "{\"hostAddress\": \"123\", \"drive0\": null}").hostAddress() == 0123);
  CHECK(RunJSON::read("ftp-user.json", "{\"hostAddress\": \"1\", \"drive0\": null}").hostAddress() == 01);
  CHECK(RunJSON::read("gateway.json", "{\"hostAddress\": \"375\", \"drive0\": null}").hostAddress() == 0375);
  CHECK(RunJSON::read("default.json", "{\"hostAddress\": \"042\", \"drive0\": null}").hostAddress() == 042);
}

TEST_CASE("RunJSON gives a run that does not say hostAddress the Alto's default Ethernet host address, 42B") {
  CHECK(RunJSON::read("bare.json", BARE_RUN).hostAddress() == 042);
}

TEST_CASE("RunJSON refuses a hostAddress the backplane cannot wire, or that the Ethernet keeps for broadcast (0), diagnostics (376B) and booting (377B) (manual 7.1)") {
  const std::vector<std::string> refused = { "\"0\"", "\"376\"", "\"377\"", "\"400\"", "\"8\"", "\"42B\"", "\"0x22\"", "\"-1\"", "\" 42\"", "\"\"", "\"0042\"" };
  for (const std::string& said : refused) {
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"hostAddress\": " + said + ", \"drive0\": null}"),
                         ("the run x.json says hostAddress " + said + ": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"").c_str(), std::invalid_argument);
  }
}

TEST_CASE("RunJSON refuses a hostAddress that is not a string, as it does a system or a control RAM") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"hostAddress\": null, \"drive0\": null}"),
                       "the run x.json says hostAddress null: it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"hostAddress\": true, \"drive0\": null}"),
                       "the run x.json says hostAddress true: it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"hostAddress\": [], \"drive0\": null}"),
                       "the run x.json says hostAddress a list: it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
}

TEST_CASE("RunJSON reads whether a run's Alto starts by itself and whether it has a power button") {
  const Run both     = RunJSON::read("x.json", "{\"power\": \"auto+button\", \"drive0\": null}");
  const Run noButton = RunJSON::read("x.json", "{\"power\": \"auto\", \"drive0\": null}");
  const Run waiting  = RunJSON::read("x.json", "{\"power\": \"button\", \"drive0\": null}");
  CHECK(both.startsByItself());
  CHECK(both.hasPowerButton());
  CHECK(noButton.startsByItself());
  CHECK_FALSE(noButton.hasPowerButton());
  CHECK_FALSE(waiting.startsByItself());
  CHECK(waiting.hasPowerButton());
}

TEST_CASE("RunJSON gives a run that does not say power an Alto that starts by itself and has a power button") {
  const Run run = RunJSON::read("bare.json", BARE_RUN);
  CHECK(run.startsByItself());
  CHECK(run.hasPowerButton());
}

TEST_CASE("RunJSON refuses a power it does not know: an Alto that neither starts by itself nor has a button could never start") {
  const std::vector<std::string> refused = { "\"off\"", "\"button+auto\"", "\"\"", "null", "true" };
  for (const std::string& said : refused) {
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"power\": " + said + ", \"drive0\": null}"),
                         ("the run x.json says power " + said + ": it is \"auto+button\", \"auto\" or \"button\"").c_str(), std::invalid_argument);
  }
}

TEST_CASE("RunJSON reads the keys that a run's Alto boots with held down; a run without them, or with an empty list, has none") {
  CHECK(RunJSON::read("netexec.json", "{\"bootKeys\": [\"BS\", \"QUOTE\"], \"drive0\": null}").bootKeys() == std::vector<std::string>({ "BS", "QUOTE" }));
  CHECK(RunJSON::read("bare.json", BARE_RUN).bootKeys().empty());
  CHECK(RunJSON::read("bare.json", "{\"bootKeys\": [], \"drive0\": null}").bootKeys().empty());
}

TEST_CASE("RunJSON refuses bootKeys that are not a list of the keys that a boot reads") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"bootKeys\": [\"BS\", \"CTRL\"], \"drive0\": null}"),
                       ("the run x.json has the boot key \"CTRL\": a boot reads only " + QuotedNames::listed(BootKeyNames::all())).c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"bootKeys\": \"BS\", \"drive0\": null}"),
                       "the run x.json says bootKeys \"BS\": it is a list of keys", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"bootKeys\": [{}], \"drive0\": null}"),
                       "the run x.json says bootKeys a list: it is a list of keys", std::invalid_argument);
}

TEST_CASE("RunJSON reads the color of the page around a run's Alto") {
  CHECK(RunJSON::read("st76.json", "{\"backgroundColor\": \"#24483e\", \"drive0\": null}").background().color() == "#24483e");
}

TEST_CASE("RunJSON gives a run that says no background gray, which the Alto does not have, so its screen stands out") {
  CHECK(RunJSON::read("bare.json", BARE_RUN).background().color() == "#808080");
}

TEST_CASE("RunJSON puts no gray around the backgroundImage of a run that says no backgroundColor, but black") {
  const Run balloons = RunJSON::read("balloons.json", "{\"backgroundImage\": \"backgrounds/balloons.png\", \"drive0\": null}");
  CHECK(balloons.background().color() == "#000000");
  CHECK_FALSE(balloons.background().hasColor());
}

TEST_CASE("RunJSON refuses a backgroundColor that is not a color written #rrggbb") {
  const std::vector<std::string> refused = { "\"green\"", "\"24483e\"", "\"\"", "null", "true" };
  for (const std::string& said : refused) {
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"backgroundColor\": " + said + ", \"drive0\": null}"),
                         ("the run x.json says backgroundColor " + said + ": it is a color written \"#rrggbb\", in hexadecimal").c_str(), std::invalid_argument);
  }
}

TEST_CASE("RunJSON reads the image of the page around a run's Alto, how it fits the page and whose it is") {
  const Run run = RunJSON::read("parc.json", "{\"backgroundImage\": \"backgrounds/parc.jpg\", \"backgroundFit\": \"tile\", \"backgroundCredit\": \"PARC, 2006\", \"drive0\": null}");
  CHECK(run.background().hasImage());
  CHECK(run.background().image() == "backgrounds/parc.jpg");
  CHECK(run.background().fit() == "tile");
  CHECK(run.background().credit() == "PARC, 2006");
}

TEST_CASE("RunJSON gives a run that does not say backgroundImage none, and fills the page with one that does not say backgroundFit") {
  const Run bare = RunJSON::read("bare.json", BARE_RUN);
  CHECK_FALSE(bare.background().hasImage());
  CHECK(bare.background().fit() == "fill");
  CHECK(bare.background().credit().empty());
}

TEST_CASE("RunJSON reads a backgroundImage from backgrounds or from restricted, relative to the page") {
  CHECK(RunJSON::read("x.json", "{\"backgroundImage\": \"restricted/backgrounds/steve.jpg\", \"drive0\": null}").background().image() == "restricted/backgrounds/steve.jpg");
}

TEST_CASE("RunJSON refuses a backgroundImage outside backgrounds and restricted, which the iOS app has not got") {
  const std::vector<std::string> refused = { "\"parc.jpg\"", "\"/backgrounds/parc.jpg\"", "\"https://x.org/backgrounds/parc.jpg\"", "\"backgrounds/../parc.jpg\"", "\"backgrounds/\"", "\"\"", "null", "true" };
  for (const std::string& said : refused) {
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"backgroundImage\": " + said + ", \"drive0\": null}"),
                         ("the run x.json says backgroundImage " + said + ": it is the path of an image in backgrounds/ or in restricted/").c_str(), std::invalid_argument);
  }
}

TEST_CASE("RunJSON refuses a backgroundFit it does not know") {
  const std::vector<std::string> refused = { "\"stretch\"", "\"\"", "null", "true" };
  for (const std::string& said : refused) {
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"backgroundFit\": " + said + ", \"drive0\": null}"),
                         ("the run x.json says backgroundFit " + said + ": it is \"fill\", \"fit\" or \"tile\"").c_str(), std::invalid_argument);
  }
}

TEST_CASE("RunJSON refuses a backgroundCredit that is not a text") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"backgroundCredit\": true, \"drive0\": null}"),
                       "the run x.json says backgroundCredit true: it is a text, whose the image is", std::invalid_argument);
}

TEST_CASE("RunJSON reads the cable a run's Alto is plugged into, and gives a run that does not say ethernet none") {
  CHECK(RunJSON::read("ftp-server.json", "{\"ethernet\": \"udp\", \"drive0\": null}").ethernet() == "udp");
  CHECK(RunJSON::read("alone.json", "{\"ethernet\": \"none\", \"drive0\": null}").ethernet() == "none");
  CHECK(RunJSON::read("bare.json", BARE_RUN).ethernet() == "none");
}

TEST_CASE("RunJSON refuses an ethernet it does not know, as it does a system or a control RAM") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"ethernet\": \"tcp\", \"drive0\": null}"),
                       "the run x.json says ethernet \"tcp\": it is \"none\" or \"udp\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"ethernet\": true, \"drive0\": null}"),
                       "the run x.json says ethernet true: it is \"none\" or \"udp\"", std::invalid_argument);
}

TEST_CASE("RunJSON names a run without a name after its file") {
  CHECK(RunJSON::read("bare.json", BARE_RUN).name() == "bare");
}

TEST_CASE("RunJSON reads a null drive 0 as no pack, with which the Alto boots nothing") {
  const Run run = RunJSON::read("bare.json", BARE_RUN);
  CHECK_FALSE(run.hasDrive0());
  CHECK(run.drive0().empty());
}

TEST_CASE("RunJSON ignores the keys it does not know") {
  CHECK(RunJSON::read("typed.json", "{\"drive0\": null, \"typed\": \"resume xmsmall.boot\"}").name() == "typed");
}

TEST_CASE("RunJSON refuses a run that is not JSON, saying why") {
  CHECK_THROWS_WITH_AS(RunJSON::read("broken.json", "{\"drive0\": "),
                       "the run broken.json is not JSON (expected a string, true, false, null, an object or a list at character 12)", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a run with no drive0") {
  CHECK_THROWS_WITH_AS(RunJSON::read("empty.json", "{\"name\": \"Empty\"}"),
                       "the run empty.json has no drive0: it names the pack of drive 0, or null", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a system it does not know, null or empty") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"system\": \"Alto III\", \"drive0\": null}"),
                       "the run x.json says system \"Alto III\": it is \"Alto I\" or \"Alto II XM\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"system\": null, \"drive0\": null}"),
                       "the run x.json says system null: it is \"Alto I\" or \"Alto II XM\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"system\": \"\", \"drive0\": null}"),
                       "the run x.json says system \"\": it is \"Alto I\" or \"Alto II XM\"", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a system or a control RAM that is a boolean") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"system\": true, \"drive0\": null}"),
                       "the run x.json says system true: it is \"Alto I\" or \"Alto II XM\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"controlRAM\": false, \"drive0\": null}"),
                       "the run x.json says controlRAM false: it is \"1K\" or \"3K\"", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a control RAM it does not know") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"controlRAM\": \"2K\", \"drive0\": null}"),
                       "the run x.json says controlRAM \"2K\": it is \"1K\" or \"3K\"", std::invalid_argument);
}

TEST_CASE("RunJSON reads the commands of a run, in order, each a label and the text the user may have typed for it") {
  const Run run = RunJSON::read("animation.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Set the date\", \"text\": \"12/18 1200\"}, "
                                                  "{\"label\": \"Load the microcode\", \"text\": \"@a\"}]}");
  REQUIRE(run.commands().size() == 2);
  CHECK(run.commands()[0].label() == "Set the date");
  CHECK(run.commands()[0].text() == "12/18 1200");
  CHECK(run.commands()[1].label() == "Load the microcode");
  CHECK(run.commands()[1].text() == "@a");
}

TEST_CASE("RunJSON reads a run with no commands, or an empty list of them, as one with no commands") {
  CHECK(RunJSON::read("bare.json", BARE_RUN).commands().empty());
  CHECK(RunJSON::read("bare.json", "{\"drive0\": null, \"commands\": []}").commands().empty());
}

TEST_CASE("RunJSON ignores the keys of a command it does not know") {
  const Run run = RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\", \"end\": \"LF\"}]}");
  CHECK(run.commands()[0].text() == "?");
}

TEST_CASE("RunJSON refuses commands that are not a list") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": \"?\"}"),
                       "the run x.json says commands \"?\": it is a list of commands, each with a label and a text", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": null}"),
                       "the run x.json says commands null: it is a list of commands, each with a label and a text", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a command with no label or no text, or one that is not a string or is empty") {
  const std::string refusal = "the run x.json has command 2 without a label or a text: a command has both, as strings";
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"text\": \"?\"}]}"), refusal.c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"label\": \"Help\"}]}"), refusal.c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"label\": \"Help\", \"text\": true}]}"), refusal.c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"label\": null, \"text\": \"?\"}]}"), refusal.c_str(), std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"commands\": [{\"label\": \"Help\", \"text\": \"?\"}, {\"label\": \"Help\", \"text\": \"\"}]}"), refusal.c_str(), std::invalid_argument);
}

TEST_CASE("RunJSON says a list where a run gives one for a field that is a text") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"system\": [], \"drive0\": null}"),
                       "the run x.json says system a list: it is \"Alto I\" or \"Alto II XM\"", std::invalid_argument);
}

TEST_CASE("RunJSON gives a run that names any of trident0 to trident7 a Trident board of 8 drives, each with the pack its key names relative to restricted/, a blank pack, or none for null or no key") {
  const Run run = RunJSON::read("spruce-server-trident.json", "{\"drive0\": \"disks/diablo/good/spruce-server.dsk\", \"trident0\": \"disks/trident/spruce-server.dsk300\", "
                                                              "\"trident1\": null, \"trident7\": \"blank T-80\"}");
  CHECK(run.hasTridentBoard());
  CHECK(run.tridents() == std::vector<std::string>({"disks/trident/spruce-server.dsk300", "", "", "", "", "", "", "blank T-80"}));
}

TEST_CASE("RunJSON gives a run with only null Trident drives a Trident board with every drive empty") {
  const Run run = RunJSON::read("x.json", "{\"drive0\": null, \"trident3\": null}");
  CHECK(run.hasTridentBoard());
  CHECK(run.tridents() == std::vector<std::string>(8, ""));
}

TEST_CASE("RunJSON gives a run that names no Trident drive no Trident board, as the standard Alto and every run before the Trident") {
  const Run run = RunJSON::read("bare.json", BARE_RUN);
  CHECK_FALSE(run.hasTridentBoard());
  CHECK(run.tridents().empty());
}

TEST_CASE("RunJSON refuses a Trident drive that is neither a pack nor null, as it refuses a system that is not a name") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"trident2\": true}"),
                       "the run x.json says trident2 true: it names a Trident pack, or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"trident0\": []}"),
                       "the run x.json says trident0 a list: it names a Trident pack, or null", std::invalid_argument);
}

TEST_CASE("RunJSON refuses a drive 0 or 1 that is neither a pack nor null, as it refuses such a Trident drive, instead of starting the Alto with no pack") {
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": true}"), "the run x.json says drive0 true: it names the pack of drive 0, or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": []}"), "the run x.json says drive0 a list: it names the pack of drive 0, or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"drive0\": null, \"drive1\": false}"), "the run x.json says drive1 false: it names the pack of drive 1, or null", std::invalid_argument);
}

TEST_CASE("RunJSON reads \"roms\" as the folder of the run's own ROM images; runs without it, or with null, use those of Xerox") {
  const Run sieve = RunJSON::read("sieve.json", "{\"roms\": \"roms/sieve\", \"drive0\": null}");
  CHECK(sieve.hasOwnROMs());
  CHECK(sieve.roms() == "roms/sieve");
  CHECK(RunJSON::read("x.json", "{\"roms\": \"roms/Sieve-2_b\", \"drive0\": null}").roms() == "roms/Sieve-2_b");
  CHECK_FALSE(RunJSON::read("bare.json", BARE_RUN).hasOwnROMs());
  CHECK_FALSE(RunJSON::read("x.json", "{\"roms\": null, \"drive0\": null}").hasOwnROMs());
}

TEST_CASE("RunJSON refuses roms that are not the name of a folder of resources/roms/") {
  for (const std::string& roms : { "\"sieve\"", "\"roms/\"", "\"roms\"", "\"\"", "\"/roms/sieve\"", "\"roms/..\"", "\"roms/../restricted\"", "\"roms/%2e%2e\"", "\"roms/sieve/\"", "\"roms/a/b\"", "\"restricted/roms\"", "true" }) {
    CAPTURE(roms);
    CHECK_THROWS_WITH_AS(RunJSON::read("x.json", "{\"roms\": " + roms + ", \"drive0\": null}"),
                         ("the run x.json says roms " + roms + ": it is \"roms/\" and the name of a folder there, of letters, digits, - and _, or null").c_str(), std::invalid_argument);
  }
}
