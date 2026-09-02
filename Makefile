# ==============================================================================
# Project Configuration
# ==============================================================================

# Compiler and Flags
CXX = clang++
CXXFLAGS_BASE = -Wall -Wextra -g -std=c++17 -stdlib=libc++
ASAN_FLAGS = -fsanitize=address -fno-omit-frame-pointer
COVERAGE_FLAGS = -fprofile-instr-generate -fcoverage-mapping

# MSYS2 Clang64 root (adjust if your MSYS2 lives elsewhere)
MINGW_PREFIX ?= C:/msys64/clang64

# Headers & libs (GoogleTest installed via pacman)
INCLUDES = -Iinclude -I$(MINGW_PREFIX)/include
LDFLAGS = -L$(MINGW_PREFIX)/lib -lgtest -lgmock -lgtest_main -lpthread

# Targets
TARGET = bin/LMS.exe
TEST_TARGET = bin/tests.exe
TEST_TARGET_ASAN = bin/tests_asan.exe
TEST_TARGET_COV = bin/tests_cov.exe

# Directories
SRCDIR = src
TESTDIR = test
BINDIR = bin
BUILDDIR = build

# Create directories if they don't exist (PowerShell/CMD friendly)
directories:
	@if not exist $(subst /,\,$(BINDIR)) mkdir $(subst /,\,$(BINDIR))
	@if not exist $(subst /,\,$(BUILDDIR)) mkdir $(subst /,\,$(BUILDDIR))

# Sources — include the current source tree depth without relying on a
# shell-specific recursive glob. Keep this list in sync if a deeper level is
# introduced.
SRCS = $(filter-out $(SRCDIR)/main.cpp, $(wildcard $(SRCDIR)/*.cpp $(SRCDIR)/*/*.cpp $(SRCDIR)/*/*/*.cpp))
MAIN_SRC = $(SRCDIR)/main.cpp
TEST_SRCS = $(wildcard $(TESTDIR)/*.cpp $(TESTDIR)/*/*.cpp $(TESTDIR)/*/*/*.cpp)

# Objects
OBJS = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SRCS))
MAIN_OBJ = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(MAIN_SRC))
TEST_OBJS = $(patsubst $(TESTDIR)/%.cpp,$(BUILDDIR)/%.test.o,$(TEST_SRCS))

ASAN_OBJS = $(patsubst %.o,%.asan.o,$(OBJS))
ASAN_TEST_OBJS = $(patsubst %.o,%.asan.o,$(TEST_OBJS))

# Combined test object lists
ALL_TEST_OBJS = $(OBJS) $(TEST_OBJS)
ALL_ASAN_TEST_OBJS = $(ASAN_OBJS) $(ASAN_TEST_OBJS)

# Final compile flags
CXXFLAGS = $(CXXFLAGS_BASE) $(INCLUDES)

# ==============================================================================
# Main Targets
# ==============================================================================

.PHONY: all clean run test memory_leak_check coverage directories

all: directories $(TARGET)

run: all
	@echo "Running the main application..."
	@./$(TARGET)

test: directories $(TEST_TARGET)
	@echo "Running tests..."
	@./$(TEST_TARGET)

memory_leak_check: directories $(TEST_TARGET_ASAN)
	@echo "Running memory leak checks with ASan..."
	@$(subst /,\,$(TEST_TARGET_ASAN)) > memory_leak_report.txt 2>&1
	@echo "Memory leak check complete. Check memory_leak_report.txt for details."

coverage: directories $(TEST_TARGET_COV)
	@echo "Running coverage-instrumented tests..."
	@./$(TEST_TARGET_COV)

# ==============================================================================
# Linking Rules
# ==============================================================================

$(TARGET): $(MAIN_OBJ) $(OBJS)
	@echo "Linking main application: $@"
	$(CXX) $^ -o $@ $(LDFLAGS)

$(TEST_TARGET): $(ALL_TEST_OBJS)
	@echo "Linking test executable: $@"
	$(CXX) $^ -o $@ $(LDFLAGS)

$(TEST_TARGET_ASAN): $(ALL_ASAN_TEST_OBJS)
	@echo "Linking ASan-enabled test executable: $@"
	$(CXX) $(ASAN_FLAGS) $^ -o $@ $(LDFLAGS)

$(TEST_TARGET_COV): $(patsubst %.o,%.cov.o,$(ALL_TEST_OBJS))
	@echo "Linking coverage-enabled test executable: $@"
	$(CXX) $(COVERAGE_FLAGS) $^ -o $@ $(LDFLAGS) -fprofile-instr-generate

# ==============================================================================
# Compilation Rules
# ==============================================================================

# Standard compilation — pattern rule supports nested directories.
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@echo "Compiling (standard) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR)/%.test.o: $(TESTDIR)/%.cpp
	@echo "Compiling (standard) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ASan compilation
$(BUILDDIR)/%.asan.o: $(SRCDIR)/%.cpp
	@echo "Compiling (ASan) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) $(ASAN_FLAGS) -c $< -o $@

$(BUILDDIR)/%.test.asan.o: $(TESTDIR)/%.cpp
	@echo "Compiling (ASan) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) $(ASAN_FLAGS) -c $< -o $@

# Coverage compilation
$(BUILDDIR)/%.cov.o: $(SRCDIR)/%.cpp
	@echo "Compiling (coverage) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

$(BUILDDIR)/%.test.cov.o: $(TESTDIR)/%.cpp
	@echo "Compiling (coverage) $< to $@"
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))"
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

# ==============================================================================
# Cleanup
# ==============================================================================

clean:
	@echo "Cleaning up object files and executables..."
	@if exist $(subst /,\,$(BUILDDIR))\*.o del /q $(subst /,\,$(BUILDDIR))\*.o
	@if exist $(subst /,\,$(BUILDDIR))\*.asan.o del /q $(subst /,\,$(BUILDDIR))\*.asan.o
	@if exist $(subst /,\,$(BUILDDIR))\*.cov.o del /q $(subst /,\,$(BUILDDIR))\*.cov.o
	@if exist $(subst /,\,$(BINDIR))\*.exe del /q $(subst /,\,$(BINDIR))\*.exe
	@if exist $(subst /,\,$(BUILDDIR)) rmdir /s /q $(subst /,\,$(BUILDDIR))
	@if exist $(BUILDDIR) rmdir /s /q $(BUILDDIR)
	@echo "Clean up complete."
