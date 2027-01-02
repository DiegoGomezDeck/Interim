# Builds the native command line tools of Interim into <repo>/build/InterimTools/.
#
#   make           dsk-ls, which lists the files of an Alto .dsk (./dsk-ls.sh at the repository root runs it),
#                  splash-picture, which paints the splash of the web and iOS from the drawing of the Alto (./build-splash.sh runs it),
#                  icon-pictures, which paints the icons of both from the same drawing (./build-icons.sh runs it),
#                  assemble-microcode, which makes the PROM images of an Alto II from microcode of our own (./assemble-microcode.sh
#                  runs it), alto-run, which runs a run file's Alto with no screen, maybe on the UDP cable (./alto-run.sh runs it), and
#                  room-operator, which runs a room's Altos with no screen and types on them what a script says
#                  (./build-ivy-pack.sh, ./build-tex-pack.sh, ./build-mockingbird-pack.sh, ./build-straw-pack.sh,
#                  ./build-beads-pack.sh, ./build-shazam-pack.sh, ./build-poplar-pack.sh, ./build-bounce-pack.sh,
#                  ./build-wopr-pack.sh and ./build-telesil-pack.sh run it)
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev), as cpp/InterimTests.

REPO_DIR := ../..
include $(REPO_DIR)/cpp/common.mk

BUILD_DIR          ?= $(BUILD_HOME)/InterimTools
OBJ_DIR            := $(BUILD_DIR)/obj
DSK_LS             := $(BUILD_DIR)/dsk-ls
ASSEMBLE_MICROCODE := $(BUILD_DIR)/assemble-microcode
ALTO_RUN           := $(BUILD_DIR)/alto-run
ROOM_OPERATOR      := $(BUILD_DIR)/room-operator
SPLASH             := $(BUILD_DIR)/splash-picture
ICONS              := $(BUILD_DIR)/icon-pictures

CXXFLAGS := $(EMULATOR_FLAGS) -O2 -flto -ffp-contract=off $(STDLIB)
LDFLAGS  := $(STDLIB) -O2 -flto

FLAGS_STAMP := $(BUILD_DIR)/flags
$(call stampFlags,$(FLAGS_STAMP),$(CXX) $(CXXFLAGS) $(LDFLAGS))

DSK_LS_SOURCES             := $(CPP_DIR)/InterimTools/dsk-ls.cpp \
                              $(wildcard $(CORE_DIR)/filesystem/*.cpp $(CORE_DIR)/words/*.cpp) $(CORE_DIR)/disk/DiabloPackLayout.cpp $(CORE_DIR)/disk/DiskAddress.cpp $(CORE_DIR)/disk/PackGeometry.cpp \
                              $(PLATFORM_CODE_DIR)/files/DiskPackFile.cpp $(wildcard $(PLATFORM_CODE_DIR)/listing/*.cpp)
ASSEMBLE_MICROCODE_SOURCES := $(CPP_DIR)/InterimTools/assemble-microcode.cpp $(wildcard $(PLATFORM_CODE_DIR)/microassembler/*.cpp $(PLATFORM_CODE_DIR)/microassembler/mu/*.cpp $(CORE_DIR)/words/*.cpp) \
                              $(CORE_DIR)/cpu/MicroInstruction.cpp $(CORE_DIR)/cpu/MicroInstructionField.cpp $(CORE_DIR)/cpu/AltoIIMicrocodePROMs.cpp \
                              $(CORE_DIR)/cpu/AltoIIConstantPROMs.cpp $(CORE_DIR)/cpu/OldDispatchPROMChip.cpp
RUNNING_SOURCES            := $(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(HOST_CODE_SOURCES) \
                              $(wildcard $(PLATFORM_CODE_DIR)/files/*.cpp $(PLATFORM_CODE_DIR)/hashing/*.cpp $(PLATFORM_CODE_DIR)/images/*.cpp $(PLATFORM_CODE_DIR)/network/*.cpp $(PLATFORM_CODE_DIR)/running/*.cpp $(PLATFORM_CODE_DIR)/screen/*.cpp $(PLATFORM_CODE_DIR)/snapshots/*.cpp)
PICTURE_SOURCES            := $(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(HOST_CODE_SOURCES) \
                              $(wildcard $(PLATFORM_CODE_DIR)/files/*.cpp $(PLATFORM_CODE_DIR)/hashing/*.cpp $(PLATFORM_CODE_DIR)/images/*.cpp $(PLATFORM_CODE_DIR)/splash/*.cpp $(PLATFORM_CODE_DIR)/icon/*.cpp)

objectsOf = $(patsubst $(CPP_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(1))

DSK_LS_OBJECTS             := $(call objectsOf,$(DSK_LS_SOURCES))
ASSEMBLE_MICROCODE_OBJECTS := $(call objectsOf,$(ASSEMBLE_MICROCODE_SOURCES))
ALTO_RUN_OBJECTS           := $(call objectsOf,$(CPP_DIR)/InterimTools/alto-run.cpp $(RUNNING_SOURCES))
ROOM_OPERATOR_OBJECTS      := $(call objectsOf,$(CPP_DIR)/InterimTools/room-operator.cpp $(RUNNING_SOURCES))
SPLASH_OBJECTS             := $(call objectsOf,$(CPP_DIR)/InterimTools/splash-picture.cpp $(PICTURE_SOURCES))
ICONS_OBJECTS              := $(call objectsOf,$(CPP_DIR)/InterimTools/icon-pictures.cpp $(PICTURE_SOURCES))

.PHONY: all clean

all: $(DSK_LS) $(ASSEMBLE_MICROCODE) $(ALTO_RUN) $(ROOM_OPERATOR) $(SPLASH) $(ICONS)

$(DSK_LS): $(DSK_LS_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(ASSEMBLE_MICROCODE): $(ASSEMBLE_MICROCODE_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(ALTO_RUN): $(ALTO_RUN_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -lz -o $@

$(ROOM_OPERATOR): $(ROOM_OPERATOR_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -lz -o $@

$(SPLASH): $(SPLASH_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -lz -o $@

$(ICONS): $(ICONS_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -lz -o $@

$(OBJ_DIR)/%.o: $(CPP_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DSK_LS_OBJECTS:.o=.d) $(ASSEMBLE_MICROCODE_OBJECTS:.o=.d) $(ALTO_RUN_OBJECTS:.o=.d) $(ROOM_OPERATOR_OBJECTS:.o=.d) $(SPLASH_OBJECTS:.o=.d) $(ICONS_OBJECTS:.o=.d)
