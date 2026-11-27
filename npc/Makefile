TOPNAME = top
NXDC_FILES = constr/${TOPNAME}.nxdc
INC_PATH = $(abspath ./csrc/include)
VSRC_PATH = $(abspath ./vsrc)

MAKEFLAGS += -s

VERILOG_SOURCES = $(shell find $(abspath ./vsrc) -name "*.v")
CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES = $(shell find $(abspath ./csrc) -name "*.c")
SOURCES = $(C_SOURCES) $(CPP_SOURCES)

NEMU_HOME ?= $(abspath ../nemu)
NEMU_SO = $(NEMU_HOME)/build/riscv32-nemu-interpreter-so


VERILATOR = verilator

VERILATOR_FLAGS += -Wall -Wno-fatal -O3 --cc --exe --trace --assert \
	--build -j 4 \
	--x-assign fast --x-initial fast \
	--Mdir $(abspath ./obj_dir) \
	-I$(VSRC_PATH) \
	$(addprefix -I, $(INC_PATH)) \
	-CFLAGS "-I$(INC_PATH) -DNEMU_SO_PATH='\"$(NEMU_SO)\"'" \
	-LDFLAGS "-lreadline -lcapstone -ldl"

IMG ?= 

ARGS ?= 


all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(SOURCES)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@echo "+ BUILD obj_dir/V$(TOPNAME)" 
	@$(VERILATOR) $(VERILATOR_FLAGS) $(VERILOG_SOURCES) $(SOURCES) --top-module $(TOPNAME)

run: sim
		$(abspath ./obj_dir/V$(TOPNAME)) $(ARGS) $(IMG)
#@echo "Write this Makefile by your self."

clean:
	rm -rf obj_dir
	rm -f  *.vcd 
	
include ../Makefile
