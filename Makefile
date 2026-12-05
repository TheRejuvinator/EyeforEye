# ============================================================
#  EyeforEye — Makefile
#
#  Quick start:
#    make          build the executable (no warnings)
#    make WARN=1   build WITH warnings (-Wall -Wextra)
#    make clean    remove build artifacts
#    make rebuild  clean + build in one step
# ============================================================

# ---- Compiler & flags -----------------------------------------
CXX      := g++                        # C++ compiler
CXXFLAGS := -std=c++17                # C++17 standard

# Warnings are OFF by default, but are an optional choice:
#   make          build WITHOUT warnings
#   make WARN=1   build WITH warnings (-Wall -Wextra)
WARN     ?= 0
ifeq ($(WARN),1)
CXXFLAGS += -Wall -Wextra
endif

LDFLAGS  :=                           # linker flags (none needed)

# ---- Sources & output -----------------------------------------
SOURCES  := main.cpp game.cpp Ai.cpp          # all source files to compile
HEADERS  := headers/helpers.hpp headers/game.hpp headers/ai.hpp   # header files (not compiled, but tracked)
TARGET   := eyeforeye                  # name of the final executable

# ---- Targets --------------------------------------------------

# all: default target (runs when you type plain `make`)
all: $(TARGET)

# $(TARGET): compile and link all sources into the executable
#   -o $@ writes the output using the target's name
#   Headers are listed as prerequisites so `make` rebuilds when a header changes
$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(SOURCES)

# clean: remove the built executable
clean:
	rm -f $(TARGET)

# rebuild: clean old artifacts, then build from scratch
rebuild: clean all

# .PHONY: declare these targets as "phony" —
# they are commands, not files, so they always run
.PHONY: all clean rebuild $(TARGET)
