# Builds and runs the C++ unit tests of Interim (cpp/Interim, cpp/InterimShared, cpp/InterimPlatform, cpp/InterimHost)
# on the command line.
#
#   make                              MODE=debug (ASan+UBSan), PLATFORM=native: build and run
#   make MODE=release                 without sanitizers, optimized
#   make build                        build only
#   make test ARGS='-tc="Word16*"'    doctest's command line
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev libclang-rt-dev).
# Outputs go to <repo>/build/InterimTests/$(PLATFORM)-$(MODE)/.

MODE     ?= debug
PLATFORM ?= native

REPO_DIR := ../..
include $(REPO_DIR)/cpp/common.mk
TESTS_DIR := $(CPP_DIR)/InterimTests

ifeq ($(PLATFORM),native)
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
  $(error The wasm unit tests run in Chrome: ./test-wasm.sh (cpp/InterimTests builds PLATFORM=native only))
else
  $(error PLATFORM must be native, got "$(PLATFORM)")
endif

BUILD_DIR  := $(REPO_DIR)/build/InterimTests/$(PLATFORM)-$(MODE)
OBJ_DIR    := $(BUILD_DIR)/obj
EXECUTABLE := $(BUILD_DIR)/$(EXECUTABLE_NAME)

CXXFLAGS := $(EMULATOR_FLAGS) -I$(TESTS_DIR)/src -isystem $(DOCTEST_DIR) $(PLATFORM_FLAGS) $(MODE_FLAGS)
LDFLAGS  := $(PLATFORM_FLAGS) $(PLATFORM_LDFLAGS) $(MODE_FLAGS)

FLAGS_STAMP := $(BUILD_DIR)/flags
$(call stampFlags,$(FLAGS_STAMP),$(CXX) $(CXXFLAGS) $(LDFLAGS))

TEST_SOURCES := $(TESTS_DIR)/main.cpp $(shell find $(TESTS_DIR)/src -name '*.cpp')
SOURCES      := $(CORE_SOURCES) $(SHARED_CODE_SOURCES) $(PLATFORM_CODE_SOURCES) $(HOST_CODE_SOURCES) $(TEST_SOURCES)
OBJECTS      := $(patsubst $(CPP_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

.PHONY: test build check-core-independence clean

test: build
	$(EXECUTABLE) $(ARGS)

build: check-core-independence $(EXECUTABLE)

check-core-independence:
	@if grep -rl 'InterimTests\|doctest' $(CORE_DIR) --include='*.cpp' --include='*.hpp' --include='*.h'; then \
	  echo "- cpp/Interim includes test code (files above)"; exit 1; fi

$(EXECUTABLE): $(OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(OBJ_DIR)/%.o: $(CPP_DIR)/%.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(REPO_DIR)/build/InterimTests

-include $(OBJECTS:.o=.d)
