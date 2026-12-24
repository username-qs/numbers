CXX      := g++
AR       := ar
CXXFLAGS := -std=c++23 -O2 -Wall -Wextra
CPPFLAGS := -Isrc/lib
LDLIBS   := -lgmpxx -lgmp

APP_SRC := $(shell find src -path src/lib -prune -o -name '*.cpp' -print)
LIB_SRC := $(shell find src/lib -name '*.cpp')

APP_BIN := $(patsubst src/%.cpp,build/%,$(APP_SRC))
APP_OBJ := $(patsubst src/%.cpp,build/obj/%.o,$(APP_SRC))
LIB_OBJ := $(patsubst src/%.cpp,build/obj/%.o,$(LIB_SRC))

LIB := build/libcommon.a
DEP := $(APP_OBJ:.o=.d) $(LIB_OBJ:.o=.d)

.PHONY: all clean
.SECONDARY: $(APP_OBJ) $(LIB_OBJ)

all: $(APP_BIN)

build/%: build/obj/%.o $(LIB)
		@mkdir -p $(@D)
			$(CXX) $(LDFLAGS) $< $(LIB) $(LDLIBS) -o $@

$(LIB): $(LIB_OBJ)
		@mkdir -p $(@D)
			rm -f $@
				$(AR) rcs $@ $^

build/obj/%.o: src/%.cpp
		@mkdir -p $(@D)
			$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
		rm -rf build

-include $(DEP)
