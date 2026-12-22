# Builds the native command line tools of Interim into <repo>/build/InterimTools/.
#
#   make           dsk-ls, which lists the files of an Alto .dsk (./dsk-ls.sh at the repository root runs it),
#                  alto-run, which runs a run file's Alto with no screen, maybe on the UDP cable (./alto-run.sh runs it), and
#                  room-operator, which runs a room's Altos with no screen and types on them what a script says
#                  (./build-ivy-pack.sh runs it)
#
# Linux needs clang with libc++ (Ubuntu: libc++-dev libc++abi-dev), as cpp/InterimTests.

CORE_DIR          := ../Interim
SHARED_CODE_DIR   := ../InterimShared
PLATFORM_CODE_DIR := ../InterimPlatform
HOST_CODE_DIR     := ../InterimHost
CPP_DIR           := ..
REPO_DIR          := ../..

ifeq ($(origin CXX),default)
  CXX := clang++
endif
ifeq ($(shell uname -s),Linux)
  STDLIB := -stdlib=libc++
endif

BUILD_DIR     := $(REPO_DIR)/build/InterimTools
OBJ_DIR       := $(BUILD_DIR)/obj
DSK_LS        := $(BUILD_DIR)/dsk-ls
ALTO_RUN      := $(BUILD_DIR)/alto-run
ROOM_OPERATOR := $(BUILD_DIR)/room-operator

CXXFLAGS := -std=c++17 -DC_CODE @$(CPP_DIR)/warning-flags.rsp -MMD -MP -O2 -flto \
            -I$(CORE_DIR) -I$(SHARED_CODE_DIR) -I$(PLATFORM_CODE_DIR) -I$(HOST_CODE_DIR) $(STDLIB)
LDFLAGS  := $(STDLIB) -O2 -flto

CORE_SOURCES          := $(wildcard $(CORE_DIR)/filesystem/*.cpp $(CORE_DIR)/words/*.cpp) $(CORE_DIR)/disk/DiskAddress.cpp $(CORE_DIR)/disk/PackGeometry.cpp
PLATFORM_CODE_SOURCES := $(PLATFORM_CODE_DIR)/files/DiskPackFile.cpp $(wildcard $(PLATFORM_CODE_DIR)/listing/*.cpp)

ALTO_RUN_CORE_SOURCES     := $(shell find $(CORE_DIR) -name '*.cpp')
ALTO_RUN_SHARED_SOURCES   := $(wildcard $(SHARED_CODE_DIR)/*.cpp)
ALTO_RUN_HOST_SOURCES     := $(shell find $(HOST_CODE_DIR) -name '*.cpp')
ALTO_RUN_PLATFORM_SOURCES := $(wildcard $(PLATFORM_CODE_DIR)/files/*.cpp $(PLATFORM_CODE_DIR)/network/*.cpp $(PLATFORM_CODE_DIR)/running/*.cpp)

CORE_OBJECTS          := $(patsubst $(CORE_DIR)/%.cpp,$(OBJ_DIR)/Interim/%.o,$(CORE_SOURCES))
PLATFORM_CODE_OBJECTS := $(patsubst $(PLATFORM_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimPlatform/%.o,$(PLATFORM_CODE_SOURCES))
DSK_LS_OBJECTS        := $(OBJ_DIR)/InterimTools/dsk-ls.o $(CORE_OBJECTS) $(PLATFORM_CODE_OBJECTS)
RUNNING_OBJECTS       := $(patsubst $(CORE_DIR)/%.cpp,$(OBJ_DIR)/Interim/%.o,$(ALTO_RUN_CORE_SOURCES)) \
                         $(patsubst $(SHARED_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimShared/%.o,$(ALTO_RUN_SHARED_SOURCES)) \
                         $(patsubst $(HOST_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimHost/%.o,$(ALTO_RUN_HOST_SOURCES)) \
                         $(patsubst $(PLATFORM_CODE_DIR)/%.cpp,$(OBJ_DIR)/InterimPlatform/%.o,$(ALTO_RUN_PLATFORM_SOURCES))
ALTO_RUN_OBJECTS      := $(OBJ_DIR)/InterimTools/alto-run.o $(RUNNING_OBJECTS)
ROOM_OPERATOR_OBJECTS := $(OBJ_DIR)/InterimTools/room-operator.o $(RUNNING_OBJECTS)

.PHONY: all clean

all: $(DSK_LS) $(ALTO_RUN) $(ROOM_OPERATOR)

$(DSK_LS): $(DSK_LS_OBJECTS)
	$(CXX) $^ $(LDFLAGS) -o $@

$(ALTO_RUN): $(ALTO_RUN_OBJECTS)
	$(CXX) $^ $(LDFLAGS) -lz -o $@

$(ROOM_OPERATOR): $(ROOM_OPERATOR_OBJECTS)
	$(CXX) $^ $(LDFLAGS) -lz -o $@

$(OBJ_DIR)/Interim/%.o: $(CORE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimShared/%.o: $(SHARED_CODE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimPlatform/%.o: $(PLATFORM_CODE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimHost/%.o: $(HOST_CODE_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/InterimTools/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DSK_LS_OBJECTS:.o=.d) $(ALTO_RUN_OBJECTS:.o=.d) $(ROOM_OPERATOR_OBJECTS:.o=.d)
