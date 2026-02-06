TOPNAME      = top

NXDC_FILES  ?= constr/${TOPNAME}.nxdc
IMG         ?=
ARGS        ?=

NEMU_HOME   ?= $(abspath ../nemu)
NEMU_SO      = $(NEMU_HOME)/build/riscv32-nemu-interpreter-so

INC_PATH     = $(abspath ./csrc/include)
VSRC_PATH    = $(abspath ./vsrc)
OBJ_DIR      = $(abspath ./obj_dir)

VERILOG_SOURCES = $(shell find $(VSRC_PATH) -name "*.v")
CPP_SOURCES     = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES       = $(shell find $(abspath ./csrc) -name "*.c")
CSOURCES         = $(C_SOURCES) $(CPP_SOURCES)



VERILATOR = verilator

VERILATOR_FLAGS_BASE = \
	-Wall \
	-Wno-fatal \
	-O3 \
	--cc \
	--exe \
	--trace \
	--build \
	-j 4 \
	--x-assign fast \
	--x-initial fast \
	--top-module $(TOPNAME) \
	--Mdir $(OBJ_DIR)

VERILATOR_INC = \
	-I$(VSRC_PATH) \
	-I$(INC_PATH) 

VERILATOR_CFLAGS = \
	-I$(INC_PATH) \
	-DNEMU_SO_PATH='"$(NEMU_SO)"'

VERILATOR_LDFLAGS = \
	-lreadline \
	-lcapstone \
	-ldl

VERILATOR_FLAGS = $(VERILATOR_FLAGS_BASE) \
	              $(VERILATOR_INC) \
				  -CFLAGS "$(VERILATOR_CFLAGS)" \
				  -LDFLAGS "$(VERILATOR_LDFLAGS)"

.PHONY: all sim run clean

all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(CSOURCES)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!

	$(VERILATOR) $(VERILATOR_FLAGS) $(VERILOG_SOURCES) $(CSOURCES) 

run: sim
		$(OBJ_DIR)/V$(TOPNAME) $(ARGS) $(IMG)
#@echo "Write this Makefile by your self."

clean:
	rm -rf obj_dir
	rm -f  *.vcd 
	
include ../Makefile
