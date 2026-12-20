# Builds and runs the C++ unit tests of Interim (cpp/Interim, cpp/InterimShared, cpp/InterimPlatform, cpp/InterimHost)
# on the command line.
#
#   make                              MODE=debug (ASan+UBSan), PLATFORM=native: build and run
#   make MODE=release                 without sanitizers, optimized
#   make PLATFORM=wasm                em++, run in node (emsdk on the PATH)
#   make build                        build only
#   make test ARGS='-tc="Word16*"'    doctest's command line
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev libclang-rt-dev).
# Outputs go to <repo>/build/InterimTests/$(PLATFORM)-$(MODE)/.

MODE     ?= debug
PLATFORM ?= native

CORE_DIR          := ../Interim
SHARED_CODE_DIR   := ../InterimShared
PLATFORM_CODE_DIR := ../InterimPlatform
HOST_CODE_DIR     := ../InterimHost
CPP_DIR           := ..
TESTS_DIR         := .
REPO_DIR          := ../..

ifeq ($(PLATFORM),native)
  ifeq ($(origin CXX),default)
    CXX := clang++
  endif
  ifeq ($(shell uname -s),Linux)
    STDLIB := -stdlib=libc++
  endif
  RUN :=
  EXECUTABLE_NAME := InterimTests
  PLATFORM_FLAGS := $(STDLIB)
  PLATFORM_LDFLAGS := -lz
  ifeq ($(MODE),debug)
    MODE_FLAGS := -O0 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer
  else ifeq ($(MODE),release)
    MODE_FLAGS := -O2 -flto
  else
    $(error MODE must be debug or release, got "$(MODE)")
  endif
else ifeq ($(PLATFORM),wasm)
  CXX := em++
  RUN := node
  EXECUTABLE_NAME := InterimTests.js
  PLATFORM_FLAGS := -fexceptions -sUSE_ZLIB=1
  PLATFORM_LDFLAGS := -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=1
  ifeq ($(MODE),debug)
    MODE_FLAGS := -O0 -g
  else ifeq ($(MODE),release)
    MODE_FLAGS := -O2
  else
    $(error MODE must be debug or release, got "$(MODE)")
  endif
else
  $(error PLATFORM must be native or wasm, got "$(PLATFORM)")
endif

BUILD_DIR  := $(REPO_DIR)/build/InterimTests/$(PLATFORM)-$(MODE)
OBJ_DIR    := $(BUILD_DIR)/obj
EXECUTABLE := $(BUILD_DIR)/$(EXECUTABLE_NAME)

CXXFLAGS := -std=c++17 -DC_CODE @$(CPP_DIR)/warning-flags.rsp -MMD -MP \
            -I$(CORE_DIR) -I$(SHARED_CODE_DIR) -I$(PLATFORM_CODE_DIR) -I$(HOST_CODE_DIR) -I$(TESTS_DIR)/src \
            -isystem $(TESTS_DIR)/third-party/doctest \
            $(PLATFORM_FLAGS) $(MODE_FLAGS)
LDFLAGS  := $(PLATFORM_FLAGS) $(PLATFORM_LDFLAGS) $(MODE_FLAGS)

FLAGS_STAMP := $(BUILD_DIR)/flags
FLAGS       := $(CXX) $(CXXFLAGS) $(LDFLAGS)
$(shell mkdir -p $(BUILD_DIR) && [ "$$(cat $(FLAGS_STAMP) 2> /dev/null)" = '$(FLAGS)' ] || echo '$(FLAGS)' > $(FLAGS_STAMP))

CORE_SOURCES          := $(shell find $(CORE_DIR) -name '*.cpp')
SHARED_CODE_SOURCES   := $(wildcard $(SHARED_CODE_DIR)/*.cpp)
PLATFORM_CODE_SOURCES := $(shell find $(PLATFORM_CODE_DIR) -name '*.cpp')
HOST_CODE_SOURCES     := $(shell find $(HOST_CODE_DIR) -name '*.cpp')
TEST_SOURCES          := $(TESTS_DIR)/main.cpp $(shell find $(TESTS_DIR)/src -name '*.cpp')

CORE_OBJECTS          := $(patsubst $(CORE_DIR)/%.cpp,$(OBJ_DIR)/Interim/%.o,$(CORE_SOURCES))
SHARED_CODE_OBJECTS   := $(patsubst $(SHARED_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimShared/%.o,$(SHARED_CODE_SOURCES))
PLATFORM_CODE_OBJECTS := $(patsubst $(PLATFORM_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimPlatform/%.o,$(PLATFORM_CODE_SOURCES))
HOST_CODE_OBJECTS     := $(patsubst $(HOST_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimHost/%.o,$(HOST_CODE_SOURCES))
TEST_OBJECTS          := $(patsubst $(TESTS_DIR)/%.cpp,$(OBJ_DIR)/InterimTests/%.o,$(TEST_SOURCES))

.PHONY: test build check-core-independence clean

test: build
	$(RUN) $(EXECUTABLE) $(ARGS)

build: check-core-independence $(EXECUTABLE)

check-core-independence:
	@if grep -rl 'InterimTests\|doctest' $(CORE_DIR) --include='*.cpp' --include='*.hpp' --include='*.h'; then \
	  echo "- cpp/Interim includes test code (files above)"; exit 1; fi

$(EXECUTABLE): $(CORE_OBJECTS) $(SHARED_CODE_OBJECTS) $(PLATFORM_CODE_OBJECTS) $(HOST_CODE_OBJECTS) $(TEST_OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(OBJ_DIR)/Interim/%.o: $(CORE_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimShared/%.o: $(SHARED_CODE_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimPlatform/%.o: $(PLATFORM_CODE_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimHost/%.o: $(HOST_CODE_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimTests/%.o: $(TESTS_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(REPO_DIR)/build/InterimTests

-include $(CORE_OBJECTS:.o=.d) $(SHARED_CODE_OBJECTS:.o=.d) $(PLATFORM_CODE_OBJECTS:.o=.d) $(HOST_CODE_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)
