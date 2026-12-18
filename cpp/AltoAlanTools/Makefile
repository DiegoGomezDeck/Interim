# Builds the native command line tools of AltoAlan into <repo>/build/AltoAlanTools/.
#
#   make           dsk-ls, which lists the files of an Alto .dsk (./dsk-ls.sh at the repository root runs it)
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev), as cpp/AltoAlanTests.

CORE_DIR          := ../AltoAlan
PLATFORM_CODE_DIR := ../AltoAlanPlatform
CPP_DIR           := ..
REPO_DIR          := ../..

ifeq ($(origin CXX),default)
  CXX := clang++
endif
ifeq ($(shell uname -s),Linux)
  STDLIB := -stdlib=libc++
endif

BUILD_DIR := $(REPO_DIR)/build/AltoAlanTools
OBJ_DIR   := $(BUILD_DIR)/obj
DSK_LS    := $(BUILD_DIR)/dsk-ls

CXXFLAGS := -std=c++17 -DC_CODE @$(CPP_DIR)/warning-flags.rsp -MMD -MP -O2 \
            -I$(CORE_DIR) -I$(PLATFORM_CODE_DIR) $(STDLIB)
LDFLAGS  := $(STDLIB)

CORE_SOURCES          := $(wildcard $(CORE_DIR)/filesystem/*.cpp $(CORE_DIR)/words/*.cpp)
PLATFORM_CODE_SOURCES := $(PLATFORM_CODE_DIR)/files/DiskPackFile.cpp $(wildcard $(PLATFORM_CODE_DIR)/listing/*.cpp)

CORE_OBJECTS          := $(patsubst $(CORE_DIR)/%.cpp,$(OBJ_DIR)/AltoAlan/%.o,$(CORE_SOURCES))
PLATFORM_CODE_OBJECTS := $(patsubst $(PLATFORM_CODE_DIR)/%.cpp,$(OBJ_DIR)/AltoAlanPlatform/%.o,$(PLATFORM_CODE_SOURCES))
DSK_LS_OBJECTS        := $(OBJ_DIR)/AltoAlanTools/dsk-ls.o $(CORE_OBJECTS) $(PLATFORM_CODE_OBJECTS)

.PHONY: all clean

all: $(DSK_LS)

$(DSK_LS): $(DSK_LS_OBJECTS)
	$(CXX) $^ $(LDFLAGS) -o $@

$(OBJ_DIR)/AltoAlan/%.o: $(CORE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/AltoAlanPlatform/%.o: $(PLATFORM_CODE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/AltoAlanTools/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DSK_LS_OBJECTS:.o=.d)
