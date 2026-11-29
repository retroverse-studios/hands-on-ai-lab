# Hands-on AI Lab. `make` builds the cartridge; `make test` runs every check
# that needs no person; `make release` copies the ROM to downloads/ for the web player.

ROM      := build/hands-on-ai-lab.bin
GEN      := build/gen
DASM_INC := $(shell dirname $$(dirname $$(readlink -f $$(which dasm))))/machines/atari2600
PY       := python3
SRC      := $(wildcard src/*.asm src/*.inc src/maths/*.inc src/rooms/*.inc)
TABLES   := $(GEN)/font.inc $(GEN)/dither.inc $(GEN)/starts.inc $(GEN)/chaos_tables.inc $(GEN)/kmeans_tables.inc $(GEN)/squares.inc $(GEN)/nn_tables.inc

all: $(ROM)

$(GEN)/font.inc: tools/make_font.py
	@mkdir -p $(GEN)
	$(PY) tools/make_font.py $@
$(GEN)/dither.inc $(GEN)/starts.inc $(GEN)/chaos_tables.inc $(GEN)/kmeans_tables.inc: tools/make_tables.py sims/nn_model.py sims/chaos_model.py sims/kmeans_model.py
	@mkdir -p $(GEN)
	$(PY) tools/make_tables.py $(GEN)
$(GEN)/squares.inc: src/maths/squares.py
	@mkdir -p $(GEN)
	$(PY) src/maths/squares.py $@
$(GEN)/nn_tables.inc: sims/nn_model.py
	@mkdir -p $(GEN)
	$(PY) sims/nn_model.py tables $@

# The ROM must be exactly 128K: 64 slices of 2K.
$(ROM): $(SRC) $(TABLES)
	dasm src/main.asm -Isrc -I$(GEN) -I$(DASM_INC) -f3 -v0 -o$@ -lbuild/hands-on-ai-lab.lst -sbuild/hands-on-ai-lab.sym
	@size=$$(wc -c < $@); if [ $$size -ne 131072 ]; then echo "FAIL: ROM is $$size bytes, not 131072"; exit 1; fi

test: $(ROM)
	$(PY) tests/maths/test_mul.py
	$(PY) tests/maths/test_net.py
	$(PY) tests/test_lab.py
	$(PY) tests/test_chaos.py
	$(PY) tests/test_kmeans.py
	$(PY) tests/test_flock.py
	sh tests/3e/run.sh

release: $(ROM)
	@mkdir -p downloads
	cp $(ROM) downloads/hands-on-ai-lab.bin

.PHONY: all test release
