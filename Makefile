CXX ?= c++
BUILD ?= build
PREFIX ?= /usr/local
CPPFLAGS += -Isrc
CXXFLAGS ?= -O2 -g0
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic -Wno-missing-field-initializers
SOURCES := $(sort $(wildcard src/*/*.cpp))
OBJECTS := $(patsubst src/%.cpp,$(BUILD)/obj/%.o,$(SOURCES))
TOOLS := cfcpp-fe cfcpp-opt cfcpp-codegen cfcpp-vm cfcpp-scan-deps cfcpp-check
BIN := $(BUILD)/bin

.PHONY: all clean test check install
all: $(BIN)/cfcpp $(TOOLS:%=$(BIN)/%)

$(BIN)/cfcpp: $(OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BIN)/cfcpp-%: $(BIN)/cfcpp
	ln -sf cfcpp $@

$(BUILD)/obj/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

test check: all
	python3 tests/run.py $(BIN)

install: all
	install -d $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(PREFIX)/lib/cfcpp
	install -m 755 $(BIN)/cfcpp $(DESTDIR)$(PREFIX)/bin/
	for name in $(TOOLS); do ln -sf cfcpp $(DESTDIR)$(PREFIX)/bin/$$name; done
	cp -R lib/c++ lib/runtime lib/drafts.json $(DESTDIR)$(PREFIX)/lib/cfcpp/

clean:
	$(RM) -r $(BUILD)/obj $(BUILD)/bin
