# The compiler host is Wasm64. Its only guest target is the checked VM.
EMXX ?= em++
NODE ?= node
WEB := $(BUILD)/browser
WEB_FLAGS := -std=c++23 -O2 -fwasm-exceptions -ffp-contract=off -sMEMORY64=1
WEB_OBJECTS := $(patsubst src/%.cpp,$(BUILD)/obj/worker/%.o,$(CORE_SOURCES))
WEB_EXPORTS := _malloc,_free,_cf_abi_version,_cf_engine_create,_cf_submit,_cf_result_bytes,_cf_result_release,_cf_engine_release

.PHONY: worker-probe worker
worker-probe: $(WEB)/probe.mjs
	$(NODE) --input-type=module -e "import {pathToFileURL} from 'node:url'; await (await import(pathToFileURL(process.argv[1]))).default()" $<

$(WEB)/probe.mjs: tests/worker_probe.cpp
	@mkdir -p $(@D)
	$(EMXX) --version
	$(EMXX) $(WEB_FLAGS) -sFILESYSTEM=0 $< -o $@

$(BUILD)/obj/worker/engine/protocol.o: $(BUILD)/obj/engine/revision.hpp
$(BUILD)/obj/worker/engine/protocol.o: override CPPFLAGS += -include $(BUILD)/obj/engine/revision.hpp
$(BUILD)/obj/worker/%.o: src/%.cpp browser/worker.mk
	@mkdir -p $(@D)
	$(EMXX) $(CPPFLAGS) $(WEB_FLAGS) -MMD -MP -c $< -o $@

-include $(WEB_OBJECTS:.o=.d)

$(WEB)/engine.mjs: $(WEB_OBJECTS)
	@mkdir -p $(@D)
	$(EMXX) $(WEB_FLAGS) --no-entry -sMODULARIZE=1 -sENVIRONMENT=worker,node \
	  -sFILESYSTEM=0 -sSTACK_SIZE=16MB -sINITIAL_MEMORY=64MB -sMAXIMUM_MEMORY=1024MB \
	  -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_RUNTIME_METHODS=HEAPU8 \
	  -sEXPORTED_FUNCTIONS=$(WEB_EXPORTS) $^ -o $@

WEB_JS := $(addprefix $(WEB)/,api.mjs worker.mjs client.mjs)
$(WEB)/%.mjs: browser/%.mjs
	@mkdir -p $(@D)
	cp $< $@

worker: $(WEB)/engine.mjs $(WEB_JS)
	python3 scripts/worker_pack.py $(WEB) $(BUILD)/obj/engine/revision.hpp

.PHONY: worker-test
worker-test: worker-probe worker $(BUILD)/wire $(BIN)/cfcpp
	python3 tests/worker.py --build $(BUILD) --json $(BUILD)/worker-report.json $(WORKER_FLAGS)
