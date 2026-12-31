# Builds the Interim Emscripten port: the core (cpp/Interim), the runs code every host and the Java SDK share
# (cpp/InterimShared), the platform code (cpp/InterimPlatform), the host code every host shares (cpp/InterimHost), the
# browser host (InterimEmscripten) and the page.
#
#   make MODE=release                              the page, in build/InterimEmscripten/release/app/ (room.html, and
#                                                  index.html, the launcher, with runs/ and rooms/ and their index.json, and roms/),
#                                                  and the page's wasm with threads (InterimAppEmscriptenThreads.js), for
#                                                  the Altos of a room's cable where the server isolates the page
#   make MODE=release tests                        the browser test programs (test/browser/*.cpp) and the host's
#                                                  doctest suite (test/unit and the tests of the shared host and
#                                                  runs code, cpp/InterimTests/src/host and src/shared), for
#                                                  test/runner's interim-browser-tests in Chrome, but
#                                                  src/host/threads: the page's wasm has no threads
#   make MODE=release unit-test PLATFORM=native    the host's doctest suite, threads too, with clang++
#
# build-wasm.sh runs it in the emscripten/emsdk image, or with a local emsdk.
# Files named *_Emscripten.cpp use Emscripten's APIs; the rest of the host is plain C++ and tested natively.

MODE     ?= release
PLATFORM ?= wasm

REPO_DIR := ..
include $(REPO_DIR)/cpp/common.mk

BROWSER_FLAGS := -sMIN_SAFARI_VERSION=150200 -sMIN_CHROME_VERSION=95 -sMIN_FIREFOX_VERSION=100

ifeq ($(MODE),release)
  MODE_FLAGS := -O2 -flto
else ifeq ($(MODE),debug)
  MODE_FLAGS := -O0 -g
else
  $(error MODE must be release or debug, got "$(MODE)")
endif

ifneq ($(FILE_PREFIX_MAP),)
  MODE_FLAGS += -ffile-prefix-map=$(FILE_PREFIX_MAP)
endif

ifeq ($(PLATFORM),wasm)
  UNIT_CXX     := em++
  UNIT_FLAGS   := -fwasm-exceptions -sUSE_ZLIB=1
  UNIT_LDFLAGS := -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=1 -sSTACK_SIZE=1MB -sFORCE_FILESYSTEM=1 \
                  -sEXPORTED_RUNTIME_METHODS=FS,ENV $(BROWSER_FLAGS)
else ifeq ($(PLATFORM),native)
  UNIT_CXX     := $(CXX)
  UNIT_FLAGS   := $(STDLIB)
  UNIT_LDFLAGS := -lz
else
  $(error PLATFORM must be wasm or native, got "$(PLATFORM)")
endif

CXX := em++

CORE_TESTS_DIR    := $(CPP_DIR)/InterimTests/src
HOST_TESTS_DIR    := $(CORE_TESTS_DIR)/host
SHARED_TESTS_DIR  := $(CORE_TESTS_DIR)/shared
HOST_DIR          := InterimEmscripten/InterimEmscripten
UNIT_TEST_DIR     := test/unit
BROWSER_TEST_DIR  := test/browser
APP_DIR           := InterimAppEmscripten
RESOURCES_DIR     := $(REPO_DIR)/resources
RUNS_DIR          := $(RESOURCES_DIR)/runs
ROOMS_DIR         := $(RESOURCES_DIR)/rooms
HELP_DIR          := $(RESOURCES_DIR)/help
SCREENSHOTS_DIR   := $(RESOURCES_DIR)/screenshots
BACKGROUNDS_DIR   := $(RESOURCES_DIR)/backgrounds
ROMS_DIR          := $(RESOURCES_DIR)/roms

WASM_BUILD     ?= $(BUILD_HOME)/InterimEmscripten
BUILD_DIR      := $(WASM_BUILD)/$(MODE)
UNIT_BUILD_DIR := $(BUILD_DIR)/unit-$(PLATFORM)

PAGE_FLAGS := $(EMULATOR_FLAGS) -I$(HOST_DIR) $(MODE_FLAGS)
TEST_FLAGS := -I$(CORE_TESTS_DIR) -isystem $(DOCTEST_DIR)

HOST_SOURCES        := $(wildcard $(HOST_DIR)/*.cpp)
PLAIN_SOURCES       := $(filter-out %_Emscripten.cpp,$(HOST_SOURCES))
UNIT_TEST_SOURCES   := $(wildcard $(UNIT_TEST_DIR)/*.cpp) $(shell find $(HOST_TESTS_DIR) -name '*.cpp') $(wildcard $(SHARED_TESTS_DIR)/*.cpp)
THREAD_TEST_SOURCES := $(shell find $(HOST_TESTS_DIR)/threads -name '*.cpp')
ifeq ($(PLATFORM),wasm)
  UNIT_TEST_SOURCES := $(filter-out $(THREAD_TEST_SOURCES),$(UNIT_TEST_SOURCES))
endif

OBJ_DIR         := $(BUILD_DIR)/obj
THREADS_OBJ_DIR := $(BUILD_DIR)/threads/obj

WASM_FLAGS   := $(PAGE_FLAGS) -fwasm-exceptions -sUSE_ZLIB=1
WASM_LDFLAGS := -lembind -sDYNAMIC_EXECUTION=0 -fwasm-exceptions -sUSE_ZLIB=1 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=1MB $(BROWSER_FLAGS) $(MODE_FLAGS)

THREADS_FLAGS   := -pthread
THREADS_LDFLAGS := -sDEFAULT_PTHREAD_STACK_SIZE=1MB -Wno-pthreads-mem-growth \
                   -sINCOMING_MODULE_JS_API=onRuntimeInitialized,mainScriptUrlOrBlob

WASM_FLAGS_STAMP    := $(BUILD_DIR)/flags
THREADS_FLAGS_STAMP := $(BUILD_DIR)/threads/flags
UNIT_FLAGS_STAMP    := $(UNIT_BUILD_DIR)/flags
$(call stampFlags,$(WASM_FLAGS_STAMP),$(CXX) $(WASM_FLAGS) $(TEST_FLAGS) $(WASM_LDFLAGS))
$(call stampFlags,$(THREADS_FLAGS_STAMP),$(CXX) $(WASM_FLAGS) $(THREADS_FLAGS) $(WASM_LDFLAGS) $(THREADS_LDFLAGS))
$(call stampFlags,$(UNIT_FLAGS_STAMP),$(UNIT_CXX) $(PAGE_FLAGS) $(TEST_FLAGS) $(UNIT_FLAGS) $(UNIT_LDFLAGS))

BROWSER_TEST_SOURCES := $(wildcard $(BROWSER_TEST_DIR)/*.cpp)
APP_SOURCES          := $(APP_DIR)/main.cpp

wasmObject = $(OBJ_DIR)/$(patsubst ../%,%,$(1:.cpp=.o))

LIB_OBJECTS          := $(foreach s,$(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(PLATFORM_CODE_SOURCES) $(HOST_CODE_SOURCES) $(HOST_SOURCES),$(call wasmObject,$(s)))
BROWSER_TEST_OBJECTS := $(foreach s,$(BROWSER_TEST_SOURCES),$(call wasmObject,$(s)))
APP_OBJECTS          := $(foreach s,$(APP_SOURCES),$(call wasmObject,$(s)))
APP_JS               := $(BUILD_DIR)/app/InterimAppEmscripten.js
THREADS_OBJECTS      := $(patsubst $(OBJ_DIR)/%,$(THREADS_OBJ_DIR)/%,$(LIB_OBJECTS) $(APP_OBJECTS))
THREADS_APP_JS       := $(BUILD_DIR)/app/InterimAppEmscriptenThreads.js
APP_FILES            := $(patsubst $(APP_DIR)/html/%,$(BUILD_DIR)/app/%,$(shell find $(APP_DIR)/html -type f))
RUN_FILES            := $(wildcard $(RUNS_DIR)/*.json)
APP_RUN_FILES        := $(patsubst $(RUNS_DIR)/%,$(BUILD_DIR)/app/runs/%,$(RUN_FILES))
RUN_LIST             := $(BUILD_DIR)/app/runs/index.json
ROOM_FILES           := $(wildcard $(ROOMS_DIR)/*.json)
APP_ROOM_FILES       := $(patsubst $(ROOMS_DIR)/%,$(BUILD_DIR)/app/rooms/%,$(ROOM_FILES))
HELP_FILES           := $(shell find $(HELP_DIR) -name '*.html')
APP_HELP_FILES       := $(patsubst $(HELP_DIR)/%,$(BUILD_DIR)/app/help/%,$(HELP_FILES))
ENTRY_PICTURES_DIR   := $(HELP_DIR)/encyclopedia/pictures
ENTRY_PICTURES       := $(wildcard $(ENTRY_PICTURES_DIR)/*.jpg $(ENTRY_PICTURES_DIR)/*.png)
APP_ENTRY_PICTURES   := $(patsubst $(HELP_DIR)/%,$(BUILD_DIR)/app/%,$(ENTRY_PICTURES))
ROOM_LIST            := $(BUILD_DIR)/app/rooms/index.json
SCREENSHOT_FILES     := $(wildcard $(SCREENSHOTS_DIR)/*.png)
APP_SCREENSHOT_FILES := $(patsubst $(SCREENSHOTS_DIR)/%,$(BUILD_DIR)/app/screenshots/%,$(SCREENSHOT_FILES))
SCREENSHOT_LIST      := $(BUILD_DIR)/app/screenshots.json
BACKGROUND_FILES     := $(wildcard $(BACKGROUNDS_DIR)/*.jpg $(BACKGROUNDS_DIR)/*.png)
APP_BACKGROUND_FILES := $(patsubst $(BACKGROUNDS_DIR)/%,$(BUILD_DIR)/app/backgrounds/%,$(BACKGROUND_FILES))
ROM_FILES            := $(wildcard $(ROMS_DIR)/*/*)
APP_ROM_FILES        := $(patsubst $(ROMS_DIR)/%,$(BUILD_DIR)/app/roms/%,$(ROM_FILES))
staleFiles            = $(filter-out $(2),$(wildcard $(1)/*))
STALE_RUN_FILES      := $(call staleFiles,$(BUILD_DIR)/app/runs,$(APP_RUN_FILES) $(RUN_LIST))
STALE_ROOM_FILES     := $(call staleFiles,$(BUILD_DIR)/app/rooms,$(APP_ROOM_FILES) $(ROOM_LIST))
STALE_SCREENSHOTS    := $(call staleFiles,$(BUILD_DIR)/app/screenshots,$(APP_SCREENSHOT_FILES))
STALE_BACKGROUNDS    := $(call staleFiles,$(BUILD_DIR)/app/backgrounds,$(APP_BACKGROUND_FILES))
STALE_ROMS           := $(call staleFiles,$(BUILD_DIR)/app/roms/*,$(APP_ROM_FILES))
STALE_FILES          := $(STALE_RUN_FILES) $(STALE_ROOM_FILES) $(STALE_SCREENSHOTS) $(STALE_BACKGROUNDS) $(STALE_ROMS)
APP_LDFLAGS          := -sFORCE_FILESYSTEM=1 -sEXPORTED_RUNTIME_METHODS=FS
LIB                  := $(BUILD_DIR)/libInterimEmscripten.a
BROWSER_TESTS        := $(patsubst $(BROWSER_TEST_DIR)/%.cpp,$(BUILD_DIR)/test/%.js,$(BROWSER_TEST_SOURCES))

unitObject = $(UNIT_BUILD_DIR)/obj/$(patsubst ../%,%,$(1:.cpp=.o))

ifeq ($(PLATFORM),wasm)
  ifneq ($(filter unit-test,$(MAKECMDGOALS)),)
    $(error The wasm unit tests run in Chrome: ./test-wasm.sh (unit-test needs PLATFORM=native))
  endif
  UNIT_TESTS   := $(BUILD_DIR)/test/InterimEmscriptenUnitTests.js
  UNIT_SOURCES := $(UNIT_TEST_SOURCES)
  UNIT_LIB     := $(LIB)
else
  UNIT_TESTS   := $(UNIT_BUILD_DIR)/InterimEmscriptenUnitTests
  UNIT_SOURCES := $(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(PLATFORM_CODE_SOURCES) $(HOST_CODE_SOURCES) $(PLAIN_SOURCES) $(UNIT_TEST_SOURCES)
endif
UNIT_OBJECTS := $(foreach s,$(UNIT_SOURCES),$(call unitObject,$(s)))

.PHONY: app pictures roms lib tests unit-test $(STALE_FILES)

app: $(APP_JS) $(THREADS_APP_JS) $(APP_FILES) $(APP_RUN_FILES) $(APP_ROOM_FILES) $(APP_HELP_FILES) $(APP_ENTRY_PICTURES) $(RUN_LIST) $(ROOM_LIST) pictures roms

pictures: $(APP_SCREENSHOT_FILES) $(SCREENSHOT_LIST) $(APP_BACKGROUND_FILES) $(STALE_BACKGROUNDS)

roms: $(APP_ROM_FILES) $(STALE_ROMS)

lib: $(LIB)

tests: app $(BROWSER_TESTS) $(UNIT_TESTS)

$(APP_JS): $(APP_OBJECTS) $(LIB) $(WASM_FLAGS_STAMP) Makefile
	@mkdir -p $(@D)
	$(CXX) $(APP_OBJECTS) $(LIB) $(WASM_LDFLAGS) $(APP_LDFLAGS) -o $@

$(THREADS_APP_JS): $(THREADS_OBJECTS) $(THREADS_FLAGS_STAMP) Makefile
	@mkdir -p $(@D)
	$(CXX) $(THREADS_OBJECTS) $(THREADS_FLAGS) $(WASM_LDFLAGS) $(THREADS_LDFLAGS) $(APP_LDFLAGS) -o $@

$(BUILD_DIR)/app/%: $(APP_DIR)/html/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/runs/%: $(RUNS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/rooms/%: $(ROOMS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/help/%: $(HELP_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/encyclopedia/%: $(HELP_DIR)/encyclopedia/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/screenshots/%: $(SCREENSHOTS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/backgrounds/%: $(BACKGROUNDS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/roms/%: $(ROMS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(STALE_FILES):
	rm $@

$(RUN_LIST): $(STALE_RUN_FILES) $(RUN_FILES) $(REPO_DIR)/tools/list-runs.sh
	@mkdir -p $(@D)
	$(REPO_DIR)/tools/list-runs.sh $(RUNS_DIR) > $@

$(ROOM_LIST): $(STALE_ROOM_FILES) $(ROOM_FILES) $(REPO_DIR)/tools/list-runs.sh
	@mkdir -p $(@D)
	$(REPO_DIR)/tools/list-runs.sh $(ROOMS_DIR) > $@

$(SCREENSHOT_LIST): $(STALE_SCREENSHOTS) $(SCREENSHOT_FILES) $(REPO_DIR)/tools/list-screenshots.sh
	@mkdir -p $(@D)
	$(REPO_DIR)/tools/list-screenshots.sh $(RESOURCES_DIR) > $@

$(LIB): $(LIB_OBJECTS)
	@mkdir -p $(@D)
	@echo "emar rcs $@ ($(words $^) objects)"
	@emar rcs $@ $^

$(BUILD_DIR)/test/%.js: $(OBJ_DIR)/$(BROWSER_TEST_DIR)/%.o $(LIB) $(WASM_FLAGS_STAMP) Makefile
	@mkdir -p $(@D)
	$(CXX) $< $(LIB) $(WASM_LDFLAGS) -o $@

$(BROWSER_TEST_OBJECTS): WASM_FLAGS += $(TEST_FLAGS) -I$(UNIT_TEST_DIR)

$(OBJ_DIR)/cpp/%.o: $(CPP_DIR)/%.cpp $(WASM_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.cpp $(WASM_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) -c $< -o $@

$(THREADS_OBJ_DIR)/cpp/%.o: $(CPP_DIR)/%.cpp $(THREADS_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) $(THREADS_FLAGS) -c $< -o $@

$(THREADS_OBJ_DIR)/%.o: %.cpp $(THREADS_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) $(THREADS_FLAGS) -c $< -o $@

.SECONDARY: $(BROWSER_TEST_OBJECTS)


unit-test: $(UNIT_TESTS)
	$(UNIT_TESTS) $(ARGS)

$(UNIT_TESTS): $(UNIT_OBJECTS) $(UNIT_LIB) $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(filter %.o %.a,$^) $(UNIT_FLAGS) $(UNIT_LDFLAGS) $(MODE_FLAGS) -o $@

$(UNIT_BUILD_DIR)/obj/cpp/%.o: $(CPP_DIR)/%.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(PAGE_FLAGS) $(TEST_FLAGS) $(UNIT_FLAGS) -c $< -o $@

$(UNIT_BUILD_DIR)/obj/%.o: %.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(PAGE_FLAGS) $(TEST_FLAGS) $(UNIT_FLAGS) -c $< -o $@

-include $(UNIT_OBJECTS:.o=.d) $(LIB_OBJECTS:.o=.d) $(BROWSER_TEST_OBJECTS:.o=.d) $(APP_OBJECTS:.o=.d) $(THREADS_OBJECTS:.o=.d)
