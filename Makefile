# ============================================================
#  EyeforEye — Makefile
#
#  Quick start:
#    make          build the executable
#    make clean    remove build artifacts
#    make rebuild  clean + build in one step
# ============================================================

# ---- Compiler & flags -----------------------------------------
CXX      := g++                        # C++ compiler
CXXFLAGS := -std=c++17 -Wall -Wextra  # C++17 standard, all warnings enabled
LDFLAGS  :=                           # linker flags (none needed)

# ---- Sources & output -----------------------------------------
SOURCES  := main.cpp                   # all source files to compile
TARGET   := eyeforeye                  # name of the final executable

# ---- Targets --------------------------------------------------

# all: default target (runs when you type plain `make`)
all: $(TARGET)

# $(TARGET): compile and link all sources into the executable
#   -o $@ writes the output using the target's name
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(SOURCES)

# clean: remove the built executable
clean:
	rm -f $(TARGET)

# rebuild: clean old artifacts, then build from scratch
rebuild: clean all

# .PHONY: declare these targets as "phony" —
# they are commands, not files, so they always run
.PHONY: all clean rebuild $(TARGET)
