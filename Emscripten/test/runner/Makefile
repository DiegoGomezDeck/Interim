# Builds the runner of the browser tests of the Interim Emscripten port, a native program that drives headless Chrome
# and WebKit through their WebDriver servers, into <repo>/build/InterimBrowserTests/<system>-<machine>/.
#
#   make              interim-browser-tests, which runs the browser tests on a build of the page:
#                     interim-browser-tests ../../../build/InterimEmscripten/release
#   make unit-test    its doctest suite
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev) and zlib (zlib1g-dev), as cpp/InterimTests.

REPO_DIR := ../../..
include $(REPO_DIR)/cpp/common.mk

BUILD_DIR  ?= $(REPO_DIR)/build/InterimBrowserTests/$(shell uname -s)-$(shell uname -m)
OBJ_DIR    := $(BUILD_DIR)/obj
RUNNER     := $(BUILD_DIR)/interim-browser-tests
UNIT_TESTS := $(BUILD_DIR)/BrowserTestsUnitTests

CXXFLAGS := $(CPP_FLAGS) -O2 -pthread -Isrc -isystem $(DOCTEST_DIR) $(STDLIB)
LDFLAGS  := $(STDLIB) -pthread -lz

FLAGS_STAMP := $(BUILD_DIR)/flags
$(call stampFlags,$(FLAGS_STAMP),$(CXX) $(CXXFLAGS) $(LDFLAGS))

SOURCES      := $(wildcard src/*.cpp)
TEST_SOURCES := $(wildcard tests/*.cpp)

OBJECTS      := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
TEST_OBJECTS := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(TEST_SOURCES))

.PHONY: all unit-test clean

all: $(RUNNER) $(UNIT_TESTS)

unit-test: $(UNIT_TESTS)
	$(UNIT_TESTS) $(ARGS)

$(RUNNER): $(OBJ_DIR)/main.o $(OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(UNIT_TESTS): $(TEST_OBJECTS) $(OBJECTS) $(FLAGS_STAMP)
	$(CXX) $(filter %.o,$^) $(LDFLAGS) -o $@

$(OBJ_DIR)/%.o: %.cpp $(FLAGS_STAMP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

-include $(OBJ_DIR)/main.d $(OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)
