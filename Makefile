# ScummVM core for Retro-Go SD.
#
#   make host        PC test build: build/host/scummvm_host <game folder>
#   make             the core (needs arm-none-eabi-gcc on PATH or GCC_PATH=...)
#
# ScummVM itself is the submodule scummvm/ (pinned); config/ holds the config.h and engine
# tables its configure produced for this build (SCUMM v0-v6 only, see config/README.md), and
# config/sources.txt the ScummVM files compiled.

SVM      := scummvm
SVM_SRC  := $(shell cat config/sources.txt)
OWN_CXX  := src/gw_system.cpp src/gw_audio_decoders.cpp src/gw_new.cpp
CODECS   := src/codecs/gwc.c src/codecs/gwc_vorbis.c src/codecs/gwc_mp3.c src/codecs/gwc_flac.c

# SCUMM v7 (Full Throttle, The Dig) cut to the console's memory; "make host-gwheap HB=build/hostref
# V7_SLIM=" builds the PC test program without the cuts, to compare
V7_SLIM  ?= -DGW_V7_SLIM
# Beneath a Steel Sky likewise ("SKY_SLIM=" for the PC test program without the cuts)
SKY_SLIM ?= -DGW_SKY_SLIM
DEFS     := -DHAVE_CONFIG_H -DENABLE_SCUMM=STATIC_PLUGIN -DENABLE_SCUMM_7_8 -DENABLE_SKY=STATIC_PLUGIN -DENABLE_CGE=STATIC_PLUGIN -DGW_CGE_SLIM -DENABLE_LURE=STATIC_PLUGIN -DGW_LURE_SLIM -DENABLE_SWORD1=STATIC_PLUGIN -DGW_SWORD1_SLIM -DENABLE_GOB=STATIC_PLUGIN -DGW_GOB_SLIM -DUSE_COKTEL_DECODER -DENABLE_CINE=STATIC_PLUGIN -DENABLE_CRUISE=STATIC_PLUGIN -DGW_CRUISE_SLIM -DENABLE_QUEEN=STATIC_PLUGIN -DGW_QUEEN_SLIM -DENABLE_DRASCULA=STATIC_PLUGIN -DGW_DRASCULA_SLIM -DENABLE_DREAMWEB=STATIC_PLUGIN -DGW_DREAMWEB_SLIM -DENABLE_TEENAGENT=STATIC_PLUGIN -DGW_TEENAGENT_SLIM -DENABLE_AGOS=STATIC_PLUGIN -DGW_AGOS_SLIM -DENABLE_SAGA=STATIC_PLUGIN -DGW_SAGA_SLIM -DENABLE_KYRA=STATIC_PLUGIN -DGW_KYRA_SLIM -DENABLE_SCI=STATIC_PLUGIN -DGW_SCI_SLIM -DENABLE_NEVERHOOD=STATIC_PLUGIN -DGW_NEVERHOOD_SLIM -DENABLE_TOUCHE=STATIC_PLUGIN -DGW_TOUCHE_SLIM -DENABLE_SWORD2=STATIC_PLUGIN -DGW_SWORD2_SLIM -DGW_CINE_SLIM $(SKY_SLIM) -DRELEASE_BUILD \
            -DDISABLE_HELP -DDISABLE_FANCY_THEMES -DDISABLE_SAVELOADCHOOSER_GRID \
            -DDISABLE_LAUNCHERDISPLAY_GRID -DDISABLE_TOWNS_DUAL_LAYER_MODE \
            -DDISABLE_PC98_RHYTHM_CHANNEL -DDISABLE_MAME_OPL -DREDUCE_MEMORY_USAGE -DGW_SCUMM_SLIM -DGW_FS_PROBE $(V7_SLIM)
INCS     := -Iconfig -I$(SVM) -I$(SVM)/engines -Isrc
CXXSTD   := -std=c++11 -fno-exceptions -fcheck-new -fno-operator-names \
            -fno-builtin-malloc -fno-builtin-calloc -fno-builtin-realloc -fno-builtin-free
# (-fno-builtin-malloc and the rest: GCC takes malloc() for a call that touches no memory of the
#  caller's, and keeps variables in registers across it -- but the heap's low-memory hooks run
#  inside malloc() and change them (AGOS's list of zone blocks: Simon 2 freed blocks twice).
#  GCC 15 assumes the same of operator new: ARM_SANE says otherwise.)
ARM_SANE := -fno-assume-sane-operators-new-delete
WARN     := -Wno-multichar -Wno-reorder -Wno-unknown-pragmas -Wno-unused-parameter

.PHONY: all host core clean dist
all: core

# patches/*.patch are applied to the submodule's working tree before anything is compiled
# (GW_SCUMM_SLIM: engine buffers cut down for the console); applying twice is a no-op.
# Checked on EVERY make, not once: anything that resets the submodule (git submodule update,
# a checkout with --recurse-submodules) takes the patch away again, and building on then gives
# exactly the "undefined Scumm::MortimerEngine / InsaneRebel / Gob::SaveLoad_v6" links and a
# heap too small for Lure and King's Quest V. The submodule must also be at the commit the repo
# pins (git submodule update --init): config/sources.txt is that ScummVM's list of files.
PATCHED  := build/.svm_patched
$(PATCHED): $(wildcard patches/*.patch) FORCE
	@mkdir -p $(dir $@)
	@if [ "$$(git -C $(SVM) rev-parse --show-toplevel 2>/dev/null)" != "$$(cd $(SVM) && pwd -P)" ]; then \
	  echo "$(SVM)/ is not checked out: git submodule update --init"; exit 1; fi
	@want=$$(git rev-parse HEAD:$(SVM)); have=$$(git -C $(SVM) rev-parse HEAD); \
	  if [ "$$want" != "$$have" ]; then echo "$(SVM)/ is at $$have, the repo pins $$want:" \
	  "git submodule update --init (config/sources.txt is the pinned one's)"; exit 1; fi
	@for p in $(wildcard patches/*.patch); do \
	  if git -C $(SVM) apply --reverse --check ../$$p 2>/dev/null; then :; \
	  else git -C $(SVM) apply ../$$p && echo "  PATCH $$p" || exit 1; fi; done
	@touch $@
.PHONY: FORCE
FORCE:

# ---------------------------------------------------------------- host
# HOSTX: extra compiler flags for the PC build; with HB= for a second build beside the first,
# e.g. "make host-gwheap HB=build/hostuc HOSTX=-funsigned-char": char as on the console (ARM)
HB       := build/host
HOST_OBJ := $(SVM_SRC:%=$(HB)/svm/%.o) $(OWN_CXX:%=$(HB)/%.o) $(CODECS:%=$(HB)/%.o) $(HB)/gen/dimuse_mixtable.o $(HB)/gen/dimuse_imctable.o $(HB)/src/platform_host.c.o $(HB)/src/osk.c.o $(HB)/src/pack.c.o

.PHONY: host-gwheap
host: $(HB)/scummvm_host

$(HB)/svm/%.cpp.o: $(SVM)/%.cpp Makefile | $(PATCHED)
	@mkdir -p $(dir $@)
	@g++ -c -O1 -g $(HOSTX) $(CXXSTD) $(WARN) $(DEFS) $(INCS) $(DEP) $< -o $@

$(HB)/svm/%.c.o: $(SVM)/%.c Makefile | $(PATCHED)
	@mkdir -p $(dir $@)
	@gcc -c -O1 -g $(HOSTX) $(DEFS) $(INCS) $(DEP) $< -o $@

$(HB)/src/%.cpp.o: src/%.cpp src/platform.h | $(PATCHED)
	@mkdir -p $(dir $@)
	g++ -c -O1 -g $(HOSTX) $(CXXSTD) $(WARN) $(DEFS) $(INCS) $(DEP) $< -o $@

$(HB)/src/%.c.o: src/%.c src/platform.h | $(PATCHED)
	@mkdir -p $(dir $@)
	gcc -c -O1 -g -Wall $< -o $@

$(HB)/src/codecs/%.c.o: src/codecs/%.c src/codecs/gwc_priv.h src/gw_codecs.h
	@mkdir -p $(dir $@)
	gcc -c -O2 -g -w $< -o $@

$(HB)/scummvm_host: $(HOST_OBJ)
	@g++ $^ -o $@ && echo "  LINK $@"

# the same with the console's heap (src/heap.c) instead of the PC's malloc: GW_HEAP_* in
# tools/host/gwheap.c set its sizes -- shows where a game runs out of memory
host-gwheap: $(HB)/scummvm_host_gwheap
$(HB)/gwheap.o: tools/host/gwheap.c src/heap.c
	gcc -c -O1 -g -DHEAP_MAP_LOG -Isrc $< -o $@
$(HB)/tlsf.o: src/third_party/tlsf/tlsf.c
	gcc -c -O1 -g -DNDEBUG $< -o $@
$(HB)/scummvm_host_gwheap: $(HOST_OBJ) $(HB)/gwheap.o $(HB)/tlsf.o
	@g++ $^ -o $@ && echo "  LINK $@"

# the same with AddressSanitizer, on the PC's malloc (tools/host/asanheap.c): a use after free or
# a write past a block's end stops with where it was freed or allocated. Its own build folder:
#   make host-asan   ->   build/hostasan/scummvm_host_asan <game folder>
.PHONY: host-asan
host-asan:
	@$(MAKE) --no-print-directory HB=build/hostasan HOSTX="-fsanitize=address -fno-omit-frame-pointer" build/hostasan/scummvm_host_asan
$(HB)/asanheap.o: tools/host/asanheap.c
	gcc -c -O1 -g -fsanitize=address $< -o $@
$(HB)/scummvm_host_asan: $(HOST_OBJ) $(HB)/asanheap.o
	@g++ -fsanitize=address $^ -o $@ && echo "  LINK $@"

# ---------------------------------------------------------------- the core
ifdef GCC_PATH
CROSS    := $(GCC_PATH)/arm-none-eabi-
else
CROSS    := arm-none-eabi-
endif
AB       := build/arm
OUT      := out/scummvm.bin
BUILD_ID := 0x4C554341                    # "LUCA": tells this core's .bin apart in /cores
MCU      := -mcpu=cortex-m7 -mtune=cortex-m7 -mthumb -mno-unaligned-access -mfpu=fpv5-d16 -mfloat-abi=hard
OPT      := -Os -ffunction-sections -fdata-sections -fno-common
# header dependencies: an object is rebuilt when a header it includes changes (a class that grew
# a member, seen by half the objects only, crashed Full Throttle on the console on 2026-11-16)
DEP      := -MMD -MP
ARM_CXX  := $(MCU) $(OPT) $(CXXSTD) $(ARM_SANE) -fno-threadsafe-statics $(WARN) $(DEFS) $(INCS) $(DEP)

SDKDEFS  := -DUSE_HAL_DRIVER -DSTM32H7B0xx -DSD_CARD=1 -DGNW_DISABLE_COMPRESSION -DIS_LITTLE_ENDIAN \
            -DCOVERFLOW=0 -DCHEAT_CODES=0 -DGNW_CORE_ENTRY_TARGET=app_main_scummvm -DSVM_BUILD_ID=$(BUILD_ID)
SDKINC   := $(addprefix -Isdk/include/,Core/Inc Core/Inc/retro-go Core/Inc/porting Core/Src/porting/lib \
            Core/Src/porting/lib/FatFs Drivers/STM32H7xx_HAL_Driver/Inc Drivers/STM32H7xx_HAL_Driver/Inc/Legacy \
            Drivers/CMSIS/Device/ST/STM32H7xx/Include Drivers/CMSIS/Include) -Isdk/src -Isrc
# DIAG: extra defines for a diagnostic build (src/platform_core.c): DIAG=-DSVM_DIAG_CLUT (what the
# palette and the frames do), DIAG=-DSVM_DIAG_TRACE (where a game hangs), DIAG=-DSVM_FORCE_PACK_COPY
# (every .gwpack copied to the flash again at each launch, to time the copy)
ARM_C    := $(MCU) $(OPT) -Wall $(SDKDEFS) $(SDKINC) $(DIAG)

# firmware calls of boot.c / platform_core.c go to the bridge; the C library stays ours (newlib)
LIBC_NAMES := memchr memcmp strchr strcmp strlen strncmp strncpy strrchr strstr strcpy strcat strtol strtod \
            isalnum isalpha isspace isupper islower isxdigit tolower toupper abort qsort pow malloc free \
            realloc rand calloc sprintf vsprintf snprintf vsnprintf sscanf atoi strcasecmp strncasecmp \
            strtoul strncat setjmp longjmp __assert_func exit cosf sqrtf log10 getenv
REDEF    := $(AB)/redefine_syms.txt

ARM_SVM  := $(SVM_SRC:%=$(AB)/svm/%.o) $(OWN_CXX:%=$(AB)/%.o) $(CODECS:%=$(AB)/%.o) $(AB)/gen/dimuse_mixtable.o $(AB)/gen/dimuse_imctable.o
ARM_OWN  := $(AB)/boot.o $(AB)/platform_core.o $(AB)/sd_onecmd.o $(AB)/osk.o $(AB)/pack.o $(AB)/gw_core_i18n.o $(AB)/heap.o $(AB)/tlsf.o $(AB)/gw_core_bridge.o $(AB)/gw_core_entry.o

# "make" builds the loader and one image per engine (see below); "make mono" the single .bin
# with every engine in it, as before
ENGINES  := scumm sky cge lure sword1 gob cine cruise queen drascula dreamweb teenagent saga agos kyra sci touche neverhood sword2
ENGDEFS_scumm  := -DENABLE_SCUMM=STATIC_PLUGIN -DENABLE_SCUMM_7_8
ENGDEFS_sky    := -DENABLE_SKY=STATIC_PLUGIN
ENGDEFS_cge    := -DENABLE_CGE=STATIC_PLUGIN
ENGDEFS_lure   := -DENABLE_LURE=STATIC_PLUGIN
ENGDEFS_sword1 := -DENABLE_SWORD1=STATIC_PLUGIN
ENGDEFS_gob    := -DENABLE_GOB=STATIC_PLUGIN
ENGDEFS_cine   := -DENABLE_CINE=STATIC_PLUGIN
ENGDEFS_cruise := -DENABLE_CRUISE=STATIC_PLUGIN
ENGDEFS_queen  := -DENABLE_QUEEN=STATIC_PLUGIN
ENGDEFS_drascula := -DENABLE_DRASCULA=STATIC_PLUGIN
ENGDEFS_dreamweb := -DENABLE_DREAMWEB=STATIC_PLUGIN
ENGDEFS_teenagent := -DENABLE_TEENAGENT=STATIC_PLUGIN
ENGDEFS_saga := -DENABLE_SAGA=STATIC_PLUGIN
ENGDEFS_agos := -DENABLE_AGOS=STATIC_PLUGIN
ENGDEFS_kyra := -DENABLE_KYRA=STATIC_PLUGIN
ENGDEFS_sci := -DENABLE_SCI=STATIC_PLUGIN
ENGDEFS_touche := -DENABLE_TOUCHE=STATIC_PLUGIN
ENGDEFS_neverhood := -DENABLE_NEVERHOOD=STATIC_PLUGIN
ENGDEFS_sword2 := -DENABLE_SWORD2=STATIC_PLUGIN
# an engine whose image has its own build of src/gw_system.cpp (the backend), with these defines
ENGGFX_gob     := -DGW_GOB_SCREEN
ENG_OUT  := $(ENGINES:%=out/scummvm/%.svm)
# ScummVM's engine data files the engines here need (copied into a game's folder on its first
# start: src/platform_core.c, provide_dat)
ENGDATA  := lure.dat drascula.dat teenagent.dat kyra.dat neverhood.dat
core: $(OUT) $(ENG_OUT) out/scummvm/engines.txt $(ENGDATA:%=out/scummvm/%)

# Kyrandia's: only Kyrandia 1 (DOS) of the six games in it (tools/kyra_dat.py)
out/scummvm/kyra.dat: $(SVM)/dists/engine-data/kyra.dat tools/kyra_dat.py | $(PATCHED)
	@mkdir -p $(dir $@)
	@python3 tools/kyra_dat.py $< $@

out/scummvm/%.dat: $(SVM)/dists/engine-data/%.dat | $(PATCHED)
	@mkdir -p $(dir $@)
	@cp $< $@

# the loader's table of engines, next to the images
out/scummvm/engines.txt: config/engines.txt
	@mkdir -p $(dir $@)
	@cp $< $@
mono: out/mono/scummvm.bin

# The release: out/scummvm-retro-go-sd.zip (unpack at the root of the SD card) and
# out/versions.md, the loader's version and the id of every engine file in it.
dist: core
	@python3 tools/versions.py out --zip out/scummvm-retro-go-sd.zip > out/versions.md
	@cat out/versions.md

$(REDEF): sdk/src/gw_core_bridge_redefine_syms.txt Makefile
	@mkdir -p $(dir $@)
	@grep -v '^#' $< | grep -v '^\s*$$' | awk 'BEGIN{split("$(LIBC_NAMES)",x," "); for(i in x) skip[x[i]]=1} !($$1 in skip)' > $@

$(AB)/svm/%.cpp.o: $(SVM)/%.cpp Makefile | $(PATCHED)
	@mkdir -p $(dir $@)
	@echo "  CXX  $<"
	@$(CROSS)g++ -c $(ARM_CXX) $< -o $@

$(AB)/svm/%.c.o: $(SVM)/%.c Makefile | $(PATCHED)
	@mkdir -p $(dir $@)
	@$(CROSS)gcc -c $(MCU) $(OPT) $(DEFS) $(INCS) $(DEP) $< -o $@

$(AB)/src/%.cpp.o: src/%.cpp src/platform.h Makefile | $(PATCHED)
	@mkdir -p $(dir $@)
	$(CROSS)g++ -c $(ARM_CXX) $< -o $@

# the audio decoders (src/gw_codecs.h): -O2, they run in the mixer
$(AB)/src/codecs/%.c.o: src/codecs/%.c src/codecs/gwc_priv.h src/gw_codecs.h
	@mkdir -p $(dir $@)
	@echo "  CC   $<"
	@$(CROSS)gcc -c $(MCU) -O2 -ffunction-sections -fdata-sections -w $< -o $@

$(AB)/boot.o $(AB)/platform_core.o $(AB)/sd_onecmd.o: $(AB)/%.o: src/%.c src/platform.h src/pack.h src/svm_xip.h src/sd_onecmd.h $(REDEF)
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) $< -o $@
	$(CROSS)objcopy --redefine-syms=$(REDEF) $@

$(AB)/gw_core_i18n.o: sdk/src/gw_core_i18n.c sdk/src/gw_core_i18n.h
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) $< -o $@

$(AB)/osk.o: src/osk.c src/osk.h src/font_cp437.h
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) $< -o $@

$(AB)/pack.o: src/pack.c src/pack.h src/platform.h
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) $< -o $@

# at the first failed allocation, the heap's map goes to scummvm.log; "make core HEAP_MAP_LOG=" leaves it out
HEAP_MAP_LOG ?= 1
$(AB)/heap.o: src/heap.c
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(MCU) -O2 -Wall -fno-builtin $(if $(HEAP_MAP_LOG),-DHEAP_MAP_LOG) -Isrc $< -o $@   # -fno-builtin: else malloc+memset becomes a call to calloc

$(AB)/tlsf.o: src/third_party/tlsf/tlsf.c
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(MCU) -O2 -DNDEBUG $< -o $@

$(AB)/gw_core_bridge.c: sdk/src/gw_core_bridge.c tools/bridge_for_newlib.py
	@mkdir -p $(dir $@)
	python3 tools/bridge_for_newlib.py $< $@

$(AB)/gw_core_bridge.o: $(AB)/gw_core_bridge.c
	$(CROSS)gcc -c $(ARM_C) -DGW_CORE_BRIDGE_DISABLE_SDK_MEMOPS -DGW_CORE_BRIDGE_DISABLE_SDK_MEMCPY \
	    -DGW_CORE_BRIDGE_DISABLE_SDK_MEMMOVE -DGW_CORE_BRIDGE_DISABLE_SDK_MEMSET -DGW_CORE_BRIDGE_DISABLE_SDK_MALLOC $< -o $@

$(AB)/gw_core_entry.o: sdk/src/gw_core_entry.S
	@mkdir -p $(dir $@)
	$(CROSS)gcc -x assembler-with-cpp -c $(MCU) $(SDKDEFS) $< -o $@

$(AB)/scummvm.elf: $(ARM_OWN) $(ARM_SVM) ld/scummvm_core.ld ld/hot_objects.ld
	@echo "  LINK $@"
	@$(CROSS)g++ $(MCU) -nostartfiles -T ld/scummvm_core.ld -Lsdk/ld -Lld \
	    -Wl,--gc-sections -Wl,--emit-relocs -Wl,--no-check-sections -Wl,-Map=$(AB)/scummvm.map \
	    $(ARM_OWN) $(ARM_SVM) -Wl,--start-group -lsupc++ -lc -lm -lgcc -Wl,--end-group -o $@

out/mono/scummvm.bin: $(AB)/scummvm.elf tools/xip_pack.py assets/header.png assets/pad.png
	@mkdir -p $(dir $@)
	$(CROSS)objcopy -O binary --only-section=.core_entry --only-section=.data $< $(AB)/ram.bin
	python3 sdk/tools/pack_core.py --elf $< --bin $(AB)/ram.bin \
	    --system-name "ScummVM" --dirname scummvm --extensions "scummvm" \
	    --header-logo assets/header.png --pad-logo assets/pad.png --logo-invert \
	    --core-name "ScummVM (LucasArts)" --version 0.1.0 \
	    --nm $(CROSS)nm --objcopy $(CROSS)objcopy --out $(AB)/packed.bin
	python3 tools/xip_pack.py --elf $< --core $(AB)/packed.bin --build-id $(BUILD_ID) --out $@

# ---------------------------------------------------------------- the loader and the engine images
# out/scummvm.bin is the loader alone (src/stub.c); out/scummvm/<engine>.svm a whole ScummVM
# with that engine only (src/svm_xip.h). On the card: /cores/scummvm.bin and /cores/scummvm/*.svm

$(AB)/stub.o: src/stub.c src/svm_xip.h $(REDEF)
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) $< -o $@
	$(CROSS)objcopy --redefine-syms=$(REDEF) $@

$(AB)/stub.elf: $(AB)/stub.o $(AB)/gw_core_i18n.o $(AB)/gw_core_bridge.o $(AB)/gw_core_entry.o ld/scummvm_stub.ld
	@echo "  LINK $@"
	@$(CROSS)gcc $(MCU) -nostartfiles -T ld/scummvm_stub.ld -Lsdk/ld -Lld -Wl,--gc-sections -Wl,-Map=$(AB)/stub.map \
	    $(AB)/stub.o $(AB)/gw_core_i18n.o $(AB)/gw_core_bridge.o $(AB)/gw_core_entry.o -Wl,--start-group -lc -lgcc -Wl,--end-group -o $@

$(OUT): $(AB)/stub.elf assets/header.png assets/pad.png
	@mkdir -p $(dir $@)
	$(CROSS)objcopy -O binary --only-section=.core_entry --only-section=.data $< $(AB)/stub_ram.bin
	python3 sdk/tools/pack_core.py --elf $< --bin $(AB)/stub_ram.bin \
	    --system-name "ScummVM" --dirname scummvm --extensions "scummvm" \
	    --header-logo assets/header.png --pad-logo assets/pad.png --logo-invert \
	    --core-name "ScummVM (LucasArts)" --version 0.1.0 \
	    --nm $(CROSS)nm --objcopy $(CROSS)objcopy --out $@

$(AB)/eng/boot.o $(AB)/eng/platform_core.o: $(AB)/eng/%.o: src/%.c src/platform.h src/pack.h src/svm_xip.h $(REDEF)
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(ARM_C) -DSVM_ENGINE_IMAGE $< -o $@
	$(CROSS)objcopy --redefine-syms=$(REDEF) $@

# ScummVM's files that belong to no engine, and each engine's own
ENG_DIRS    := $(ENGINES:%=engines/%/)
SVM_COMMON  := $(filter-out $(foreach d,$(ENG_DIRS),$(d)%) base/plugins.cpp,$(SVM_SRC))
ARM_COMMON  := $(SVM_COMMON:%=$(AB)/svm/%.o) $(OWN_CXX:%=$(AB)/%.o) $(CODECS:%=$(AB)/%.o) $(AB)/gen/dimuse_mixtable.o $(AB)/gen/dimuse_imctable.o
ARM_ENGOWN  := $(AB)/eng/boot.o $(AB)/eng/platform_core.o $(AB)/sd_onecmd.o $(AB)/osk.o $(AB)/pack.o $(AB)/gw_core_i18n.o $(AB)/heap.o $(AB)/tlsf.o $(AB)/gw_core_bridge.o
ENGDEFS_ALL := $(foreach e,$(ENGINES),$(ENGDEFS_$(e)))

define ENGINE_RULES
# the table of plugins, with this engine alone
$(AB)/eng/$(1)/plugins.o: $(SVM)/base/plugins.cpp Makefile | $(PATCHED)
	@mkdir -p $$(dir $$@)
	@$(CROSS)g++ -c $(MCU) $(OPT) $(CXXSTD) $(ARM_SANE) -fno-threadsafe-statics $(WARN) $(filter-out $(ENGDEFS_ALL),$(DEFS)) $(ENGDEFS_$(1)) $(INCS) $(DEP) $$< -o $$@

ARM_ENG_$(1) := $$(patsubst %,$(AB)/svm/%.o,$$(filter engines/$(1)/%,$(SVM_SRC)))
ifneq ($(ENGGFX_$(1)),)
$(AB)/eng/$(1)/gw_system.o: src/gw_system.cpp src/platform.h Makefile | $(PATCHED)
	@mkdir -p $$(dir $$@)
	$(CROSS)g++ -c $(ARM_CXX) $(ENGGFX_$(1)) $$< -o $$@
$(AB)/eng/$(1)/platform_core.o: src/platform_core.c src/platform.h src/pack.h src/svm_xip.h Makefile $(REDEF)
	@mkdir -p $$(dir $$@)
	$(CROSS)gcc -c $(ARM_C) -DSVM_ENGINE_IMAGE $(ENGGFX_$(1)) $$< -o $$@
	$(CROSS)objcopy --redefine-syms=$(REDEF) $$@
ARM_ENGOWN_$(1) := $$(patsubst $(AB)/eng/platform_core.o,$(AB)/eng/$(1)/platform_core.o,$(ARM_ENGOWN))
ARM_COMMON_$(1) := $$(filter-out $(AB)/src/gw_system.cpp.o,$(ARM_COMMON)) $(AB)/eng/$(1)/gw_system.o
else
ARM_ENGOWN_$(1) := $(ARM_ENGOWN)
ARM_COMMON_$(1) := $(ARM_COMMON)
endif
$(AB)/eng/$(1)/scummvm.elf: $$(ARM_ENGOWN_$(1)) $$(ARM_COMMON_$(1)) $$(ARM_ENG_$(1)) $(AB)/eng/$(1)/plugins.o ld/scummvm_engine.ld ld/hot_objects.ld
	@echo "  LINK $$@"
	@$(CROSS)g++ $(MCU) -nostartfiles -T ld/scummvm_engine.ld -Lsdk/ld -Lld \
	    -Wl,--gc-sections -Wl,--emit-relocs -Wl,--no-check-sections -Wl,-Map=$(AB)/eng/$(1)/scummvm.map \
	    $$(ARM_ENGOWN_$(1)) $$(ARM_COMMON_$(1)) $$(ARM_ENG_$(1)) $(AB)/eng/$(1)/plugins.o -Wl,--start-group -lsupc++ -lc -lm -lgcc -Wl,--end-group -o $$@

out/scummvm/$(1).svm: $(AB)/eng/$(1)/scummvm.elf tools/xip_pack.py
	@mkdir -p $$(dir $$@)
	$(CROSS)objcopy -O binary --only-section=.core_entry --only-section=.data $$< $(AB)/eng/$(1)/ram.bin
	python3 tools/xip_pack.py --elf $$< --engine $(AB)/eng/$(1)/ram.bin --build-id $(BUILD_ID) --out $$@
endef
$(foreach e,$(ENGINES),$(eval $(call ENGINE_RULES,$(e))))

clean:
	rm -rf build out

# Digital iMUSE's mixer and IMC tables as const data (SCUMM v7): generated on the build machine
.SECONDARY: build/gen/dimuse_mixtable.c build/gen/dimuse_imctable.c
build/gen/dimuse_%.c: tools/gen/dimuse_%.c
	@mkdir -p $(dir $@)
	cc -O2 $< -o build/gen/dimuse_$*_gen && build/gen/dimuse_$*_gen > $@

$(HB)/gen/%.o: build/gen/%.c
	@mkdir -p $(dir $@)
	gcc -c -O1 $< -o $@

$(AB)/gen/%.o: build/gen/%.c
	@mkdir -p $(dir $@)
	$(CROSS)gcc -c $(MCU) -O2 $< -o $@


-include $(shell find build -name '*.d' 2>/dev/null)
