# Hands-on AI Lab. `make` builds the cartridge; `make test` runs every check
# that needs no person; `make release` copies the ROM to downloads/ for the web player.
# The framework is the lab kit, copied into kit/: see kit/KIT.md.

NAME     := hands-on-ai-lab
KIT      := kit
ROM      := build/$(NAME).bin
GEN      := build/gen
DASM_INC := $(shell dirname $$(dirname $$(readlink -f $$(which dasm))))/machines/atari2600
PY       := python3
SRC      := $(wildcard src/*.asm src/*.inc src/maths/*.inc src/rooms/*.inc $(KIT)/src/*.inc)
MORE     := $(GEN)/darts_base.inc $(GEN)/darts_zp0.inc $(GEN)/darts_tables.inc $(GEN)/pegs_base.inc $(GEN)/pegs_zp0.inc $(GEN)/pegs_tables.inc $(GEN)/walkers_base.inc $(GEN)/walkers_zp0.inc $(GEN)/walkers_tables.inc $(GEN)/wires_base.inc $(GEN)/wires_zp0.inc $(GEN)/wires_tables.inc $(GEN)/wires_data.inc $(GEN)/drinks_base.inc $(GEN)/drinks_zp0.inc $(GEN)/drinks_tables.inc $(GEN)/eliza_base.inc $(GEN)/eliza_zp0.inc $(GEN)/eliza_tables.inc $(GEN)/animals_base.inc $(GEN)/animals_zp0.inc $(GEN)/animals_tables.inc $(GEN)/animals_data.inc $(GEN)/fake_base.inc $(GEN)/fake_zp0.inc $(GEN)/fake_tables.inc $(GEN)/fake_data.inc
TABLES   := $(GEN)/rows.inc $(GEN)/font.inc $(GEN)/dither.inc $(GEN)/squares.inc $(GEN)/starts.inc $(GEN)/chaos_tables.inc $(GEN)/kmeans_tables.inc $(GEN)/tree_tables.inc $(GEN)/neuron_tables.inc $(GEN)/life_tables.inc $(GEN)/datasaurus_tables.inc $(GEN)/bestfit_tables.inc $(GEN)/nearly_tables.inc $(GEN)/gpt_sq.inc $(GEN)/route_exp.inc $(GEN)/hexapawn_tables.inc $(GEN)/maze_tables.inc $(GEN)/hopfield_tables.inc $(GEN)/threshold_tables.inc $(GEN)/threshold_xtables.inc $(GEN)/steps_data.inc $(GEN)/nextword_tables.inc $(GEN)/nextword_data.inc $(GEN)/nextword_room.inc $(GEN)/slope_tables.inc $(GEN)/map_tables.inc $(GEN)/map_pic.inc $(GEN)/exam_tables.inc $(GEN)/exam_data.inc $(GEN)/exam_text.inc $(GEN)/coin_tables.inc $(GEN)/coin_text.inc $(GEN)/words_tables.inc $(GEN)/words_text.inc $(GEN)/pieces_tables.inc $(GEN)/breed_tables.inc $(MORE) $(GEN)/nn_tables.inc

all: $(ROM)

# The kit's tables.
$(GEN)/font.inc: $(KIT)/tools/make_font.py
	@mkdir -p $(GEN)
	$(PY) $(KIT)/tools/make_font.py $@
$(GEN)/dither.inc: $(KIT)/tools/make_dither.py
	@mkdir -p $(GEN)
	$(PY) $(KIT)/tools/make_dither.py $@
$(GEN)/squares.inc: $(KIT)/tools/make_squares.py
	@mkdir -p $(GEN)
	$(PY) $(KIT)/tools/make_squares.py $@
# This cartridge's.
$(GEN)/starts.inc $(GEN)/chaos_tables.inc $(GEN)/kmeans_tables.inc $(GEN)/tree_tables.inc $(GEN)/neuron_tables.inc $(GEN)/life_tables.inc $(GEN)/datasaurus_tables.inc $(GEN)/bestfit_tables.inc $(GEN)/nearly_tables.inc $(GEN)/gpt_sq.inc $(GEN)/route_exp.inc $(GEN)/hexapawn_tables.inc $(GEN)/maze_tables.inc $(GEN)/hopfield_tables.inc $(GEN)/threshold_tables.inc $(GEN)/threshold_xtables.inc $(GEN)/steps_data.inc $(GEN)/nextword_tables.inc $(GEN)/nextword_data.inc $(GEN)/nextword_room.inc $(GEN)/slope_tables.inc $(GEN)/map_tables.inc $(GEN)/map_pic.inc $(GEN)/exam_tables.inc $(GEN)/exam_data.inc $(GEN)/exam_text.inc $(GEN)/coin_tables.inc $(GEN)/coin_text.inc $(GEN)/words_tables.inc $(GEN)/words_text.inc $(GEN)/pieces_tables.inc $(GEN)/breed_tables.inc $(MORE): tools/make_tables.py tools/make_more.py src/rooms/room_base.tpl src/rooms/room_base_zp.tpl sims/room_base.py sims/darts_model.py sims/pegs_model.py sims/walkers_model.py sims/wires_model.py sims/drinks_model.py sims/eliza_model.py sims/animals_model.py sims/fake_model.py sims/breed_model.py sims/pieces_model.py sims/words_model.py sims/coin_model.py sims/exam_model.py sims/lab_map.py sims/slope_model.py sims/nextword_model.py sims/drift_model.py sims/threshold_model.py sims/hopfield_model.py sims/maze_model.py sims/hexapawn_model.py sims/route_model.py sims/gpt_model.py notebooks/titles_gpt_8bit.npz sims/nearly_model.py data/titles.txt sims/bestfit_model.py sims/datasaurus_model.py data/datasaurus.txt sims/nn_model.py sims/chaos_model.py sims/kmeans_model.py sims/tree_model.py sims/neuron_model.py sims/life_model.py
	@mkdir -p $(GEN)
	$(PY) tools/make_tables.py $(GEN)
$(GEN)/rows.inc: tools/make_rows.py $(KIT)/tools/rows.py sims/lab_map.py
	@mkdir -p $(GEN)
	$(PY) tools/make_rows.py $@
$(GEN)/nn_tables.inc: sims/nn_model.py
	@mkdir -p $(GEN)
	$(PY) sims/nn_model.py tables $@

# The ROM must be exactly 256K: 128 slices of 2K.
$(ROM): $(SRC) $(TABLES)
	dasm src/main.asm -Isrc -I$(KIT)/src -I$(GEN) -I$(DASM_INC) -f3 -v0 -o$@ -lbuild/$(NAME).lst -sbuild/$(NAME).sym
	@size=$$(wc -c < $@); if [ $$size -ne 262144 ]; then echo "FAIL: ROM is $$size bytes, not 262144"; exit 1; fi

# Every check. The first is that kit/ is as it was copied; the last two are the kit's own.
test: $(ROM)
	$(PY) $(KIT)/tools/vendor.py --check .
	$(PY) tests/maths/test_net.py
	$(PY) tests/test_map.py
	$(PY) tests/test_lab.py
	$(PY) tests/test_chaos.py
	$(PY) tests/test_kmeans.py
	$(PY) tests/test_flock.py
	$(PY) tests/test_tree.py
	$(PY) tests/test_neuron.py
	$(PY) tests/test_life.py
	$(PY) tests/test_datasaurus.py
	$(PY) tests/test_bestfit.py
	$(PY) tests/test_meanmedian.py
	$(PY) tests/test_nearly.py
	$(PY) tests/test_mandel.py
	$(PY) tests/test_gpt.py
	$(PY) tests/test_route.py
	$(PY) tests/test_hexapawn.py
	$(PY) tests/test_maze.py
	$(PY) tests/test_hopfield.py
	$(PY) tests/test_ant.py
	$(PY) tests/test_oneline.py
	$(PY) tests/test_threshold.py
	$(PY) tests/test_steps.py
	$(PY) tests/test_nextword.py
	$(PY) tests/test_slope.py
	$(PY) tests/test_exam.py
	$(PY) tests/test_coin.py
	$(PY) tests/test_words.py
	$(PY) tests/test_pieces.py
	$(PY) tests/test_breed.py
	$(PY) tests/test_darts.py
	$(PY) tests/test_pegs.py
	$(PY) tests/test_walkers.py
	$(PY) tests/test_wires.py
	$(PY) tests/test_drinks.py
	$(PY) tests/test_eliza.py
	$(PY) tests/test_animals.py
	$(PY) tests/test_fake.py
	$(PY) $(KIT)/tests/test_mul.py
	sh $(KIT)/tests/3e/run.sh

release: $(ROM)
	@mkdir -p downloads
	cp $(ROM) downloads/$(NAME).bin

# Frame by frame in the 6507 model, with the longest time of each unit of work:
#   make run ARGS="--frames 900 down@15 fire@60 fire@120"
WATCH := RfJudge@78,RfText@78,RfInput@78,TqText@76,TqInput@76,ElWipe@75,ElWrite@75,ElText@75,ElInput@75,DkGlass@74,DkFill@74,DkText@74,DkInput@74,WbSet@72,WbShow@72,WbNext@72,WbCount@72,WbCodes@72,WbDraw@72,WbEdit@72,WbWait@72,WbText@72,WbInput@72,RwStep@71,RwText@71,RwInput@71,RwBuild@71,PgBoard@70,PgAnim@70,PgBall@70,PgText@70,PgInput@70,DtDart@69,DtPanel1@69,DtText@69,DtInput@69,DtClear@69,BrClear@68,BrMut@68,BrBox@68,BrDraw@68,BrMarks@68,BrText@68,BrInput@68,TkInitS@67,TkCount@67,TkScan@67,TkMerge@67,TkLine@67,TkText@67,TkInput@67,GbWipe@65,GbScale@65,GbErase@65,GbNeedle@65,GbText@65,GbInput@65,BcMin@63,BcWipe@63,BcCol@63,BcSpan@63,BcAxisS@63,BcText@63,BcInput@63,ExWipe@61,ExFgScore@61,ExGlyphs@61,ExField@61,ExBlink@61,ExBack@61,ExText@61,ExInput@61,ExChunk@61,ExWalk@61,MPic@60,MHuts@60,MBoat@60,MMove@60,MText@60,MInput@60,IcedUnit@2,IcedText@2,NetHid@2,NetOut@2,NetUpdHid@2,NetUpdOut@2,CellDone@2,ChaosText@3,ChaosFrame@3,Dot@3,ClearStep@3,KmUnit@4,KmText@12,KmPlace@12,KmInput@4,KmFresh@4,FLook@6,FSteer@6,FCount@6,FPosts@6,FPost@6,FlockMake@6,FlockText@6,FlockFrame@6,TrUnit@7,TrText@7,TrInput@7,OnUnit@8,OnText@8,OnInput@8,LfUnit@9,LfText@9,LfInput@9,DsAdd@13,DsStat@13,DsText@13,DsClear@13,BfUnit@19,BfText@19,BfInput@19,BfCalc@19,NeLetter@21,NeText@21,NeInput@21,MbStep@36,MbText@36,MbInput@36,GpStep@37,GpText@37,GpInput@37,GqQkv@38,GqQc@38,GaScore@39,GaVal@39,GdTop@39,GdShare@39,GdWalk@39,GdOdds@39,GfFc@40,GfOut@40,GhProj@42,GhPrep@42,GhFin@42,GhRow@42,RtUnit@44,RtText@44,RtInput@44,RtMove@44,RtMake1@45,RtDist@45,RtLen@45,RtTry@45,HxStep@46,HxText@46,HxInput@46,MzUnit@48,MzText@48,MzInput@48,MzStep@48,HfUnit@49,HfText@50,HfInput@49,HfStep@49,LaWork@51,LaStep@51,LaText@51,LaInput@51,OlWork@52,OlHalf@52,OlRuleP@52,OlFirst@52,OlText@52,OlInput@52,TdScan@54,TdRow@53,TdLine@53,TdText@54,TdInput@53,WsBox@55,WsMarks@55,WsClear@55,WsBead@55,WsText@55,WsInput@55,WsWipe@55,NxCopy@57,NxWrap@57,NxVal@58,NxPctJ@58,NxDraw@57,NxRoll@58,NxInput@57,NxSqrt@58,NxR8@58,NxR1@58,NxR2@58,NxR7@58,NxR0@58,NxR6@58,NxR9@58,NxSBuild@57,NxSDraw@57,NxBars@57,NxLBuild@57,NxLDraw@57,NxPcts@57,NxStat1@57,NxStat2@57,NxKnob@57,BsWipe@59,BsCAt@59,BsCErr@59,BsCDraw@59,BsLabel@59,BsEAt@59,BsEErr@59,BsESlp@59,BsErase@59,BsBPos@59,BsBall@59,BsStep@59,BsFoot@59,BsText@59,BsInput@59,MmSeq@20,MmCalc@20,MmAbove@20,MmStaff@20,MmLineU@20,MmLabel@20,MmNumber@20,MmInput@20,GetRow,PutRow,DrawStr,DrawCell,HelpStep,Plot,ClearCol,SetCursor
run: $(ROM)
	$(PY) $(KIT)/tools/run_rom.py $(ROM) build/$(NAME).sym --watch $(WATCH) --split IcedUnit:kk --split KmUnit:X --split TrUnit:X --split OnUnit:X --split LfUnit:X --split DsStat:X --split BfUnit:X --split BfCalc:X --split MbStep:X --split MbText:X --split GpStep:X --split RtUnit:X --split RtText:X --split HxStep:HXST --split MzUnit:MZJOB --split HfUnit:HFJOB --split HfText:HFDIRTY $(ARGS)

.PHONY: all test release run
