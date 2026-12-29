CXX ?= c++
ABI_REFERENCE ?= clang++
CLANG_FORMAT ?= clang-format
CLANG_TIDY ?= clang-tidy
COVERAGE_CXX ?= clang++
LLVM_COV ?= llvm-cov
LLVM_PROFDATA ?= llvm-profdata
BUILD ?= build
PREFIX ?= /usr/local
CPPFLAGS += -Isrc
CXXFLAGS ?= -O2 -g0
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic -Wno-missing-field-initializers
SOURCES := $(sort $(wildcard src/*/*.cpp))
CORE_SOURCES := $(filter src/base/% src/front/% src/ir/% src/engine/%,$(SOURCES))
NATIVE_SOURCES := $(filter src/backend/% src/tools/%,$(SOURCES))
CORE_OBJECTS := $(patsubst src/%.cpp,$(BUILD)/obj/%.o,$(CORE_SOURCES))
NATIVE_OBJECTS := $(patsubst src/%.cpp,$(BUILD)/obj/%.o,$(NATIVE_SOURCES))
CORE := $(BUILD)/lib/libcfcpp.a
TOOLS := cfcpp-fe cfcpp-opt cfcpp-codegen cfcpp-vm cfcpp-scan-deps cfcpp-check cfcpp-cl
BIN := $(BUILD)/bin

.PHONY: all clean test check install regression conformance conformance-all conformance-strict numeric future
all: $(BIN)/cfcpp $(TOOLS:%=$(BIN)/%) $(BIN)/cfcpp-sysroot $(BIN)/cfcpp-verify

$(BIN)/cfcpp-verify: scripts/verify.py
	@mkdir -p $(@D)
	install -m 755 $< $@

$(BIN)/cfcpp-sysroot: scripts/sysroot.py
	@mkdir -p $(@D)
	install -m 755 $< $@

.PHONY: core
core: $(CORE)

$(CORE): $(CORE_OBJECTS)
	@mkdir -p $(@D)
	$(RM) $@.tmp
	$(AR) rcs $@.tmp $^
	mv -f $@.tmp $@

$(BIN)/cfcpp: $(NATIVE_OBJECTS) $(CORE)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@.tmp
	mv -f $@.tmp $@

$(BIN)/cfcpp-%: $(BIN)/cfcpp
	ln -sfn cfcpp $@

# Refresh the revision marker on a new checkout without rebuilding the core
# when only the marker's timestamp would change.
.PHONY: revision-check
$(BUILD)/obj/engine/revision.hpp: revision-check
	@mkdir -p $(@D)
	@printf '#define CFCPP_REVISION "%s"\n' "$$(git rev-parse --verify HEAD 2>/dev/null || echo unknown)" > $@.tmp
	@if cmp -s $@.tmp $@; then $(RM) $@.tmp; else mv -f $@.tmp $@; fi

$(BUILD)/obj/engine/protocol.o: $(BUILD)/obj/engine/revision.hpp
$(BUILD)/obj/engine/protocol.o: override CPPFLAGS += -include $(BUILD)/obj/engine/revision.hpp

$(BUILD)/obj/ir/eval.o: override CXXFLAGS += -frounding-math
$(BUILD)/obj/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(CORE_OBJECTS:.o=.d) $(NATIVE_OBJECTS:.o=.d)

test check: regression embedding provider-parity protocol conformance

.PHONY: embedding provider-parity darwin
$(BUILD)/embedding: tests/embedding.cpp $(CORE)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

embedding: $(BUILD)/embedding
	$(BUILD)/embedding

$(BUILD)/providers: tests/providers.cpp $(BUILD)/obj/tools/files.o $(CORE)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

provider-parity: all $(BUILD)/providers $(BUILD)/wire
	python3 tests/providers.py --bin $(BIN) --consumer $(BUILD)/providers --wire $(BUILD)/wire

darwin: all
	python3 tests/darwin.py --compiler $(BIN)/cfcpp $(DARWIN_FLAGS)
	python3 tests/abi.py --compiler $(BIN)/cfcpp --reference $(ABI_REFERENCE) --targets aarch64-darwin --json $(BUILD)/abi-darwin.json --ld=ld $(DARWIN_FLAGS)

.PHONY: protocol
$(BUILD)/obj/tests/wire.o: tests/wire.c src/engine/cfcpp.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=c11 -Wall -Wextra -UNDEBUG -pthread -c $< -o $@

$(BUILD)/wire: $(BUILD)/obj/tests/wire.o $(CORE)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -pthread -o $@

protocol: all $(BUILD)/wire
	python3 tests/protocol.py --bin $(BIN) --consumer $(BUILD)/wire

.PHONY: wasm
wasm: all
	node tests/wasm.mjs $(BIN)

.PHONY: argument-order
argument-order: all
	python3 tests/argument_order.py --bin $(BIN)

.PHONY: roadmap
roadmap: all embedding provider-parity protocol argument-order
	CFCPP_REVISION="$(shell git rev-parse HEAD 2>/dev/null)" \
	  CFCPP_HOST_COMPILER="$(shell $(CXX) --version | head -1)" \
	  CFCPP_BUILD_FLAGS="$(CPPFLAGS) $(CXXFLAGS)" \
	  python3 tests/roadmap.py --bin $(BIN) --json $(BUILD)/roadmap.json $(ROADMAP_FLAGS)

UCD_FLAGS = $(if $(UCD_ARCHIVE),--archive "$(UCD_ARCHIVE)")
.PHONY: unicode format-unicode
format-unicode: all
	python3 tests/format_unicode.py --compiler $(BIN)/cfcpp $(UCD_FLAGS)

unicode: $(BUILD)/unicode-test
	python3 tests/check_unicode.py $(UCD_FLAGS) $<

$(BUILD)/unicode-test: tests/unicode.cpp $(BUILD)/obj/front/unicode.o
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

.PHONY: abi
abi: all
	python3 tests/abi.py --compiler $(BIN)/cfcpp --reference $(ABI_REFERENCE) --json $(BUILD)/abi.json $(ABI_FLAGS)

.PHONY: fenv-diff
fenv-diff: all
	python3 tests/fenv_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(FENV_FLAGS)

.PHONY: path-diff
path-diff: all
	python3 tests/path_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(PATH_FLAGS)

.PHONY: regex-diff
regex-diff: all
	python3 tests/regex_diff.py --compiler $(BIN)/cfcpp $(REGEX_FLAGS)

.PHONY: string-edits
string-edits: all
	python3 tests/string_edits.py --compiler $(BIN)/cfcpp --json $(BUILD)/string-edits.json $(STRING_FLAGS)

.PHONY: virtual-bases
virtual-bases: all
	python3 tests/virtual_bases.py --compiler $(BIN)/cfcpp --json $(BUILD)/virtual-bases.json $(VIRTUAL_FLAGS)

.PHONY: bitset
bitset: all
	python3 tests/bitset_exact.py --compiler $(BIN)/cfcpp --json $(BUILD)/bitset.json $(BITSET_FLAGS)

.PHONY: ratio
ratio: all
	python3 tests/ratio_exact.py --compiler $(BIN)/cfcpp-check --json $(BUILD)/ratio.json $(RATIO_FLAGS)

.PHONY: calendar-range
calendar-range: all
	$(BIN)/cfcpp -std=c++20 -O2 tests/programs/calendar_range.cpp -o $(BUILD)/calendar-range
	$(BUILD)/calendar-range

.PHONY: zone-diff
zone-diff: all
	python3 tests/zone_diff.py --compiler $(BIN)/cfcpp $(ZONE_FLAGS)

.PHONY: chrono-parse
chrono-parse: all
	python3 tests/chrono_parse.py --compiler $(BIN)/cfcpp

.PHONY: chrono-format
chrono-format: all
	python3 tests/chrono_parse.py --compiler $(BIN)/cfcpp --format

.PHONY: arithmetic
arithmetic: all
	python3 tests/integer_arithmetic.py --compiler $(BIN)/cfcpp --json $(BUILD)/arithmetic.json $(ARITHMETIC_FLAGS)

.PHONY: special-diff
special-diff: all
	python3 tests/polynomial_diff.py --compiler $(BIN)/cfcpp $(POLYNOMIAL_FLAGS)
	python3 tests/special_diff.py --compiler $(BIN)/cfcpp $(SPECIAL_FLAGS)
	python3 tests/elliptic_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(ELLIPTIC_FLAGS)
	python3 tests/bessel_diff.py --compiler $(BIN)/cfcpp $(BESSEL_FLAGS)

.PHONY: complex-diff
complex-diff: all
	python3 tests/complex_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(COMPLEX_FLAGS)

.PHONY: gamma-diff
gamma-diff: all
	python3 scripts/math_coefficients.py --check
	python3 tests/gamma_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(GAMMA_FLAGS)

.PHONY: math-diff
math-diff: all
	python3 tests/elementary_diff.py --compiler $(BIN)/cfcpp $(ELEMENTARY_FLAGS)
	python3 tests/trig_diff.py --compiler $(BIN)/cfcpp $(TRIG_FLAGS)
	python3 tests/power_diff.py --compiler $(BIN)/cfcpp $(POWER_FLAGS)
	python3 tests/math_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) $(MATH_FLAGS)

.PHONY: random-exact
random-exact: all
	python3 tests/random_exact.py --compiler $(BIN)/cfcpp --json $(BUILD)/random-exact.json $(RANDOM_FLAGS)

numeric: all ratio arithmetic
	python3 tests/charconv_exact.py --compiler $(BIN)/cfcpp --count 512
	python3 tests/charconv_exact.py --compiler $(BIN)/cfcpp --extended --count 512
	python3 tests/float_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) --count 8192
	python3 tests/float_diff.py --compiler $(BIN)/cfcpp --reference $(CXX) --extended --count 8192

.PHONY: builtin-audit
builtin-audit: all
	python3 tests/builtin_audit.py --compiler $(BIN)/cfcpp --json $(BUILD)/builtins.json

regression: builtin-audit
	python3 tests/run.py $(BIN)

.PHONY: verify-ir
verify-ir: all
	python3 tests/verification/run.py --bin $(BIN) --json $(BUILD)/verification.json --artifacts $(BUILD)/obligations $(VERIFY_FLAGS)

.PHONY: verify-storage
verify-storage: all
	python3 tests/verification/storage.py --bin $(BIN) --json $(BUILD)/storage.json --artifacts $(BUILD)/storage $(STORAGE_FLAGS)

TESTS := python3 tests/conformance/run.py --bin $(BIN)
future: all
	python3 tests/run.py $(BIN) Future
	$(TESTS) --future --strict --json $(BUILD)/future.json --junit $(BUILD)/future.xml $(TEST_FLAGS)

.PHONY: coverage coverage-build
coverage-build:
	$(MAKE) BUILD="$(BUILD)/coverage" CXX="$(COVERAGE_CXX)" \
	  CXXFLAGS="$(CXXFLAGS) -O1 -fprofile-instr-generate -fcoverage-mapping" \
	  LDFLAGS="$(LDFLAGS) -fprofile-instr-generate" all

coverage: coverage-build
	python3 tests/conformance/source_coverage.py --bin "$(BUILD)/coverage/bin" \
	  --json "$(BUILD)/coverage.json" --llvm-cov "$(LLVM_COV)" \
	  --llvm-profdata "$(LLVM_PROFDATA)" $(COVERAGE_FLAGS)

.PHONY: upstream bootstrap-audit bootstrap-native
upstream: all
	python3 tests/conformance/upstream.py --bin $(BIN) --cache $(BUILD)/upstream \
	  --json $(BUILD)/upstream.json $(UPSTREAM_FLAGS)

bootstrap-audit: all
	python3 tests/conformance/upstream.py --bin $(BIN) --suite bootstrap \
	  --json $(BUILD)/bootstrap.json $(BOOTSTRAP_FLAGS)

BOOTSTRAP_SYSROOT ?= /
bootstrap-native: all
	python3 tests/conformance/upstream.py --bin $(BIN) --suite bootstrap \
	  --bootstrap-sysroot "$(BOOTSTRAP_SYSROOT)" --json $(BUILD)/bootstrap-native.json $(BOOTSTRAP_FLAGS)

.PHONY: differential
differential: all
	python3 tests/conformance/differential.py --bin $(BIN) --json $(BUILD)/differential.json $(DIFFERENTIAL_FLAGS)

.PHONY: inventory
inventory: all
	python3 tests/conformance/inventory.py --bin $(BIN) --json $(BUILD)/inventory.json $(INVENTORY_FLAGS)

conformance: all
	python3 tests/conformance/test_runner.py
	$(TESTS) --json $(BUILD)/conformance.json --junit $(BUILD)/conformance.xml $(TEST_FLAGS)

conformance-all: all
	python3 tests/conformance/test_runner.py
	$(TESTS) --targets all --json $(BUILD)/matrix.json --junit $(BUILD)/matrix.xml $(TEST_FLAGS)

conformance-strict: all
	$(TESTS) --strict --json $(BUILD)/strict.json --junit $(BUILD)/strict.xml $(TEST_FLAGS)

install: all
	install -d $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(PREFIX)/lib/cfcpp
	install -m 755 $(BIN)/cfcpp $(BIN)/cfcpp-sysroot $(BIN)/cfcpp-verify $(DESTDIR)$(PREFIX)/bin/
	for name in $(TOOLS); do ln -sf cfcpp $(DESTDIR)$(PREFIX)/bin/$$name; done
	cp -R lib/c++ lib/runtime lib/drafts.json $(DESTDIR)$(PREFIX)/lib/cfcpp/
	install -d $(DESTDIR)$(PREFIX)/share/licenses/cfcpp
	install -m 644 LICENSE $(DESTDIR)$(PREFIX)/share/licenses/cfcpp/LICENSE
	install -m 644 licenses/Unicode.txt $(DESTDIR)$(PREFIX)/share/licenses/cfcpp/Unicode.txt

# Test fixtures are inputs to the lexer and diagnostics. Their spelling,
# line breaks and columns are part of the test.
STYLE_FILES := $(SOURCES) tests/wire.c src/engine/cfcpp.h tests/embedding.cpp tests/providers.cpp tests/programs/clock_ids.cpp tests/unicode.cpp tests/abi/varargs.cpp tests/verification/scalars.cpp tests/verification/byte_laws.cpp $(wildcard src/*/*.hpp examples/*.cpp examples/modules/*.cpp examples/modules/*.cppm lib/c++/include/* lib/c++/include/__cf/*)
STYLE_FILES := $(filter-out lib/c++/include/__cf,$(STYLE_FILES))
TIDY_CHECKS := $(addprefix tidy-,$(SOURCES))

.PHONY: format format-check naming-check style $(TIDY_CHECKS)
style: format-check naming-check
format:
	$(CLANG_FORMAT) -i $(STYLE_FILES)
format-check:
	$(CLANG_FORMAT) --dry-run --Werror $(STYLE_FILES)
naming-check: $(TIDY_CHECKS)
$(TIDY_CHECKS):
	$(CLANG_TIDY) --quiet $(@:tidy-%=%) -- $(CPPFLAGS) -std=c++23

clean:
	$(RM) -r $(BUILD)/obj $(BUILD)/bin $(WEB) $(BUILD)/worker-report.json $(CORE) $(BUILD)/embedding $(BUILD)/providers $(BUILD)/wire $(BUILD)/unicode-test
	$(RM) $(BUILD)/random-exact.json $(BUILD)/abi-darwin.json $(BUILD)/roadmap.json $(BUILD)/inventory.json
	$(RM) $(BUILD)/builtins.json $(BUILD)/differential.json $(BUILD)/coverage.json
	$(RM) $(BUILD)/upstream.json $(BUILD)/bootstrap.json
	$(RM) -r $(BUILD)/coverage
	$(RM) $(foreach report,conformance matrix strict future,$(BUILD)/$(report).json $(BUILD)/$(report).xml)

include browser/worker.mk
