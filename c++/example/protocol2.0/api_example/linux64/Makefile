#---------------------------------------------------------------------
# Dynamixel API Test Example Makefile for Linux64
# Automatically builds all .cpp files as separate executables
#---------------------------------------------------------------------

# Compiler
CXX = g++

# Format
FORMAT = -m64

# Include directory
INCDIR = ../../../../include

# Library directory and name
LIBDIR = ../../../../build/linux64
LIBNAME = dxl_x64_cpp

# Include path
INCLUDES = -I$(INCDIR) -I$(INCDIR)/dynamixel_sdk

# Compiler flags
CXXFLAGS = -O2 -O3 -DLINUX -D_GNU_SOURCE -Wall $(INCLUDES) $(FORMAT) -g -std=c++17

# Linker flags
LFLAGS = -Wl,-rpath,$(LIBDIR) -L$(LIBDIR)

# Library flags
LIBS = -l$(LIBNAME) -lrt

# Source files (automatically find all .cpp files in current directory)
SOURCES = $(wildcard *.cpp)

# Executable files (one for each source file)
EXECUTABLES = $(SOURCES:.cpp=)

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Build rules
.PHONY: all clean help list

# Build all executables
all: $(EXECUTABLES)
	@echo "Build complete: $(EXECUTABLES)"

# Rule to build each executable from its corresponding source file
%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LFLAGS) $(LIBS)
	@echo "Built: $@"

# Rule to build object files (if needed)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLES)
	@echo "Clean complete"

list:
	@echo "Source files found: $(SOURCES)"
	@echo "Executables to build: $(EXECUTABLES)"

help:
	@echo "Available targets:"
	@echo "  all     - Build all executables from .cpp files (default)"
	@echo "  clean   - Remove built files"
	@echo "  list    - List source files and target executables"
	@echo "  help    - Show this help message"
	@echo ""
	@echo "Individual executables can be built by name, e.g.:"
	@echo "  make dynamixel_api_test"
	@echo "  make dynamixel_api_test1"
