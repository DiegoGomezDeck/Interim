# Builds the Interim Emscripten port: the core (cpp/Interim), the runs code every host and the Java SDK share
# (cpp/InterimShared), the platform code (cpp/InterimPlatform), the host code every host shares (cpp/InterimHost), the
# browser host (InterimEmscripten) and the page.
#
#   make MODE=release                              the page, in build/InterimEmscripten/release/app/ (alto.html, and
#                                                  index.html, the launcher, with runs/ and rooms/ and their index.json)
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

BROWSER_FLAGS := -sMIN_SAFARI_VERSION=150200 -sMIN_CHROME_VERSION=95 -sMIN_FIREFOX_VERSION=100

ifeq ($(MODE),release)
  MODE_FLAGS := -O2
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
  UNIT_NAME    := InterimEmscriptenUnitTests.js
  UNIT_FLAGS   := -fwasm-exceptions -sUSE_ZLIB=1
  UNIT_LDFLAGS := -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=1 -sSTACK_SIZE=1MB -sFORCE_FILESYSTEM=1 \
                  -sEXPORTED_RUNTIME_METHODS=FS,ENV $(BROWSER_FLAGS)
else ifeq ($(PLATFORM),native)
  ifeq ($(origin CXX),default)
    UNIT_CXX := clang++
  else
    UNIT_CXX := $(CXX)
  endif
  ifeq ($(shell uname -s),Linux)
    STDLIB ?= -stdlib=libc++
  endif
  UNIT_FLAGS   := $(STDLIB)
  UNIT_LDFLAGS := -lz
else
  $(error PLATFORM must be wasm or native, got "$(PLATFORM)")
endif

CXX := em++

REPO_DIR          := ..
CPP_DIR           := ../cpp
CORE_DIR          := ../cpp/Interim
SHARED_CODE_DIR   := ../cpp/InterimShared
PLATFORM_CODE_DIR := ../cpp/InterimPlatform
HOST_CODE_DIR     := ../cpp/InterimHost
CORE_TESTS_DIR    := ../cpp/InterimTests/src
HOST_TESTS_DIR    := $(CORE_TESTS_DIR)/host
SHARED_TESTS_DIR  := $(CORE_TESTS_DIR)/shared
DOCTEST_DIR       := ../cpp/InterimTests/third-party/doctest
HOST_DIR          := InterimEmscripten/InterimEmscripten
UNIT_TEST_DIR     := test/unit
BROWSER_TEST_DIR  := test/browser
APP_DIR           := InterimAppEmscripten
RUNS_DIR          := $(REPO_DIR)/resources/runs
ROOMS_DIR         := $(REPO_DIR)/resources/rooms

BUILD_DIR      := $(REPO_DIR)/build/InterimEmscripten/$(MODE)
UNIT_BUILD_DIR := $(BUILD_DIR)/unit-$(PLATFORM)

COMMON_FLAGS := -std=c++17 -DC_CODE @$(CPP_DIR)/warning-flags.rsp -MMD -MP \
                -I$(CORE_DIR) -I$(SHARED_CODE_DIR) -I$(PLATFORM_CODE_DIR) -I$(HOST_CODE_DIR) -I$(CORE_TESTS_DIR) -I$(HOST_DIR) \
                $(MODE_FLAGS)

CORE_SOURCES          := $(shell find $(CORE_DIR) -name '*.cpp')
SHARED_CODE_SOURCES   := $(wildcard $(SHARED_CODE_DIR)/*.cpp)
HOST_SOURCES          := $(wildcard $(HOST_DIR)/*.cpp)
PLAIN_SOURCES         := $(filter-out %_Emscripten.cpp,$(HOST_SOURCES))
PLATFORM_CODE_SOURCES := $(shell find $(PLATFORM_CODE_DIR) -name '*.cpp')
HOST_CODE_SOURCES     := $(shell find $(HOST_CODE_DIR) -name '*.cpp')
UNIT_TEST_SOURCES     := $(wildcard $(UNIT_TEST_DIR)/*.cpp) $(shell find $(HOST_TESTS_DIR) -name '*.cpp') $(wildcard $(SHARED_TESTS_DIR)/*.cpp)
THREAD_TEST_SOURCES   := $(shell find $(HOST_TESTS_DIR)/threads -name '*.cpp')
ifeq ($(PLATFORM),wasm)
  UNIT_TEST_SOURCES := $(filter-out $(THREAD_TEST_SOURCES),$(UNIT_TEST_SOURCES))
endif

OBJ_DIR := $(BUILD_DIR)/obj

WASM_FLAGS   := $(COMMON_FLAGS) -fwasm-exceptions -sUSE_ZLIB=1
WASM_LDFLAGS := -lembind -sDYNAMIC_EXECUTION=0 -fwasm-exceptions -sUSE_ZLIB=1 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=1MB $(BROWSER_FLAGS) $(MODE_FLAGS)

stampFlags = $(shell mkdir -p $(dir $(1)) && [ "$$(cat $(1) 2> /dev/null)" = '$(2)' ] || echo '$(2)' > $(1))

WARNING_FLAGS    := $(shell cat $(CPP_DIR)/warning-flags.rsp)
WASM_FLAGS_STAMP := $(BUILD_DIR)/flags
UNIT_FLAGS_STAMP := $(UNIT_BUILD_DIR)/flags
$(call stampFlags,$(WASM_FLAGS_STAMP),$(CXX) $(WASM_FLAGS) $(WASM_LDFLAGS) $(WARNING_FLAGS))
$(call stampFlags,$(UNIT_FLAGS_STAMP),$(UNIT_CXX) $(COMMON_FLAGS) $(UNIT_FLAGS) $(UNIT_LDFLAGS) $(WARNING_FLAGS))

BROWSER_TEST_SOURCES := $(wildcard $(BROWSER_TEST_DIR)/*.cpp)
APP_SOURCES          := $(APP_DIR)/main.cpp

wasmObject = $(OBJ_DIR)/$(patsubst ../%,%,$(1:.cpp=.o))

LIB_OBJECTS          := $(foreach s,$(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(PLATFORM_CODE_SOURCES) $(HOST_CODE_SOURCES) $(HOST_SOURCES),$(call wasmObject,$(s)))
BROWSER_TEST_OBJECTS := $(foreach s,$(BROWSER_TEST_SOURCES),$(call wasmObject,$(s)))
APP_OBJECTS          := $(foreach s,$(APP_SOURCES),$(call wasmObject,$(s)))
APP_JS               := $(BUILD_DIR)/app/InterimAppEmscripten.js
APP_FILES            := $(patsubst $(APP_DIR)/html/%,$(BUILD_DIR)/app/%,$(shell find $(APP_DIR)/html -type f))
RUN_FILES            := $(wildcard $(RUNS_DIR)/*.json)
APP_RUN_FILES        := $(patsubst $(RUNS_DIR)/%,$(BUILD_DIR)/app/runs/%,$(RUN_FILES))
RUN_LIST             := $(BUILD_DIR)/app/runs/index.json
ROOM_FILES           := $(wildcard $(ROOMS_DIR)/*.json)
APP_ROOM_FILES       := $(patsubst $(ROOMS_DIR)/%,$(BUILD_DIR)/app/rooms/%,$(ROOM_FILES))
ROOM_LIST            := $(BUILD_DIR)/app/rooms/index.json
staleFiles            = $(filter-out $(2),$(wildcard $(1)/*.json))
STALE_RUN_FILES      := $(call staleFiles,$(BUILD_DIR)/app/runs,$(APP_RUN_FILES) $(RUN_LIST))
STALE_ROOM_FILES     := $(call staleFiles,$(BUILD_DIR)/app/rooms,$(APP_ROOM_FILES) $(ROOM_LIST))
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

.PHONY: app lib tests unit-test $(STALE_RUN_FILES) $(STALE_ROOM_FILES)

app: $(APP_JS) $(APP_FILES) $(APP_RUN_FILES) $(APP_ROOM_FILES) $(RUN_LIST) $(ROOM_LIST)

lib: $(LIB)

tests: app $(BROWSER_TESTS) $(UNIT_TESTS)

$(APP_JS): $(APP_OBJECTS) $(LIB) $(WASM_FLAGS_STAMP) Makefile
	@mkdir -p $(@D)
	$(CXX) $(APP_OBJECTS) $(LIB) $(WASM_LDFLAGS) $(APP_LDFLAGS) -o $@

$(BUILD_DIR)/app/%: $(APP_DIR)/html/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/runs/%: $(RUNS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(BUILD_DIR)/app/rooms/%: $(ROOMS_DIR)/%
	@mkdir -p $(@D)
	cp $< $@

$(STALE_RUN_FILES) $(STALE_ROOM_FILES):
	rm $@

$(RUN_LIST): $(STALE_RUN_FILES) $(RUN_FILES) $(REPO_DIR)/tools/list-runs.sh
	@mkdir -p $(@D)
	$(REPO_DIR)/tools/list-runs.sh $(RUNS_DIR) > $@

$(ROOM_LIST): $(STALE_ROOM_FILES) $(ROOM_FILES) $(REPO_DIR)/tools/list-runs.sh
	@mkdir -p $(@D)
	$(REPO_DIR)/tools/list-runs.sh $(ROOMS_DIR) > $@

$(LIB): $(LIB_OBJECTS)
	@mkdir -p $(@D)
	@echo "emar rcs $@ ($(words $^) objects)"
	@emar rcs $@ $^

$(BUILD_DIR)/test/%.js: $(OBJ_DIR)/$(BROWSER_TEST_DIR)/%.o $(LIB) $(WASM_FLAGS_STAMP) Makefile
	@mkdir -p $(@D)
	$(CXX) $< $(LIB) $(WASM_LDFLAGS) -o $@

$(OBJ_DIR)/cpp/%.o: ../cpp/%.cpp $(WASM_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) -c $< -o $@

$(OBJ_DIR)/$(BROWSER_TEST_DIR)/%.o: $(BROWSER_TEST_DIR)/%.cpp $(WASM_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) -I$(UNIT_TEST_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: %.cpp $(WASM_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(CXX) $(WASM_FLAGS) -c $< -o $@

.SECONDARY: $(BROWSER_TEST_OBJECTS)


unit-test: $(UNIT_TESTS)
	$(UNIT_TESTS) $(ARGS)

$(UNIT_TESTS): $(UNIT_OBJECTS) $(UNIT_LIB) $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(filter %.o %.a,$^) $(UNIT_FLAGS) $(UNIT_LDFLAGS) $(MODE_FLAGS) -o $@

$(UNIT_BUILD_DIR)/obj/cpp/InterimTests/src/host/%.o: $(HOST_TESTS_DIR)/%.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(COMMON_FLAGS) $(UNIT_FLAGS) -isystem $(DOCTEST_DIR) -c $< -o $@

$(UNIT_BUILD_DIR)/obj/cpp/InterimTests/src/shared/%.o: $(SHARED_TESTS_DIR)/%.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(COMMON_FLAGS) $(UNIT_FLAGS) -isystem $(DOCTEST_DIR) -c $< -o $@

$(UNIT_BUILD_DIR)/obj/cpp/%.o: ../cpp/%.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(COMMON_FLAGS) $(UNIT_FLAGS) -c $< -o $@

$(UNIT_BUILD_DIR)/obj/%.o: %.cpp $(UNIT_FLAGS_STAMP)
	@mkdir -p $(@D)
	$(UNIT_CXX) $(COMMON_FLAGS) $(UNIT_FLAGS) -isystem $(DOCTEST_DIR) -c $< -o $@

-include $(UNIT_OBJECTS:.o=.d) $(LIB_OBJECTS:.o=.d) $(BROWSER_TEST_OBJECTS:.o=.d) $(APP_OBJECTS:.o=.d)
