TOPNAME = ysyxSoCFull
NXDC_FILES = constr/${TOPNAME}.nxdc
INC_PATH = $(abspath ./csrc/include)
VSRC_PATH = $(abspath ./vsrc)
SOC_HOME = $(abspath ../ysyxSoC)
export NVBOARD_HOME ?= $(abspath ../nvboard)

MAKEFLAGS += -s

include $(NVBOARD_HOME)/scripts/nvboard.mk

SRC_AUTO_BIND = $(abspath ./obj_dir/auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	@mkdir -p $(dir $@)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@

NPC_VSRC = $(filter-out %/sram.v %/uart.v %/axi_err_slave.v, $(shell find $(VSRC_PATH) -name "*.v"))
SOC_VSRC = $(SOC_HOME)/build/ysyxSoCFull.v $(shell find $(SOC_HOME)/perip -name "*.v")
VERILOG_SOURCES = $(NPC_VSRC) $(SOC_VSRC)

CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES = $(shell find $(abspath ./csrc) -name "*.c")
SOURCES = $(C_SOURCES) $(CPP_SOURCES) $(SRC_AUTO_BIND)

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
	-CFLAGS "$(addprefix -I, $(INC_PATH)) -DNEMU_SO_PATH='\"$(NEMU_SO)\"'" \
	-LDFLAGS "$(NVBOARD_ARCHIVE) -lreadline -lcapstone -ldl $(LDFLAGS)"

IMG ?= 
ARGS ?= 

PERF_SCALE ?= train
perf:
	$(MAKE) -C $(abspath ../am-kernels/benchmarks/microbench) ARCH=riscv32e-ysyxsoc mainargs=$(PERF_SCALE) ARGS="-b" run

all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(SOURCES) $(NVBOARD_ARCHIVE)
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
