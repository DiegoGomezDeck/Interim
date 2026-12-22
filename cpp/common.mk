# What the Makefiles of cpp/InterimTests, cpp/InterimTools, Emscripten and Emscripten/test/runner share: the native
# compiler, the folders and sources of the emulator, the flags every C++ is compiled with and the flags stamp.
# Each of them sets REPO_DIR and then includes it.

BUILD_HOME        := $(abspath $(REPO_DIR))/build
CPP_DIR           := $(REPO_DIR)/cpp
CORE_DIR          := $(CPP_DIR)/Interim
SHARED_CODE_DIR   := $(CPP_DIR)/InterimShared
PLATFORM_CODE_DIR := $(CPP_DIR)/InterimPlatform
HOST_CODE_DIR     := $(CPP_DIR)/InterimHost
DOCTEST_DIR       := $(CPP_DIR)/InterimTests/third-party/doctest

CORE_SOURCES          := $(shell find $(CORE_DIR) -name '*.cpp')
SHARED_CODE_SOURCES   := $(shell find $(SHARED_CODE_DIR) -name '*.cpp')
PLATFORM_CODE_SOURCES := $(shell find $(PLATFORM_CODE_DIR) -name '*.cpp')
HOST_CODE_SOURCES     := $(shell find $(HOST_CODE_DIR) -name '*.cpp')

ifeq ($(origin CXX),default)
  CXX := clang++
endif
ifeq ($(shell uname -s),Linux)
  STDLIB := -stdlib=libc++
endif

STOP_AT_WARNINGS := $(if $(INTERIM_WARNINGS_STOP_THE_BUILD),-Werror)

CPP_FLAGS      := -std=c++17 @$(CPP_DIR)/warning-flags.rsp $(STOP_AT_WARNINGS) -MMD -MP
EMULATOR_FLAGS := $(CPP_FLAGS) -DC_CODE \
                  -I$(CORE_DIR) -I$(SHARED_CODE_DIR) -I$(PLATFORM_CODE_DIR) -I$(HOST_CODE_DIR)

WARNING_FLAGS := $(shell cat $(CPP_DIR)/warning-flags.rsp)
stampOf        = $(dir $(1)) $(filter-out $(STOP_AT_WARNINGS),$(2)) $(WARNING_FLAGS)
stampFlags     = $(shell mkdir -p $(dir $(1)) && [ "$$(cat $(1) 2> /dev/null)" = '$(stampOf)' ] || echo '$(stampOf)' > $(1))
