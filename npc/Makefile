TOPNAME = ysyxSoCFull
#NXDC_FILES = constr/${TOPNAME}.nxdc
INC_PATH = $(abspath ./csrc/include)
VSRC_PATH = $(abspath ./vsrc)
SOC_HOME = $(abspath ../ysyxSoC)

MAKEFLAGS += -s

NPC_VSRC = $(filter-out %/sram.v %/uart.v %/axi_err_slave.v, $(shell find $(VSRC_PATH) -name "*.v"))
SOC_VSRC = $(SOC_HOME)/build/ysyxSoCFull.v $(shell find $(SOC_HOME)/perip -name "*.v")
VERILOG_SOURCES = $(NPC_VSRC) $(SOC_VSRC)

CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES = $(shell find $(abspath ./csrc) -name "*.c")
SOURCES = $(C_SOURCES) $(CPP_SOURCES)

NEMU_HOME ?= $(abspath ../nemu)
NEMU_SO = $(NEMU_HOME)/build/riscv32-nemu-interpreter-so

VERILATOR = verilator

VERILATOR_FLAGS += --cc --exe --trace --assert -O3 -Wno-fatal \
	--timescale "1ns/1ns" --no-timing --autoflush \
	--build -j 4 \
	--x-assign fast --x-initial fast \
	--Mdir $(abspath ./obj_dir) \
	-I$(VSRC_PATH) \
	-I$(SOC_HOME)/perip/uart16550/rtl \
	-I$(SOC_HOME)/perip/spi/rtl \
	$(addprefix -I, $(INC_PATH)) \
	-CFLAGS "-I$(INC_PATH) -DNEMU_SO_PATH='\"$(NEMU_SO)\"'" \
	-LDFLAGS "-lreadline -lcapstone -ldl"
IMG ?= 

ARGS ?= -b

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
