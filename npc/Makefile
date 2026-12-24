SIM_ENV ?= soc
INC_PATH = $(abspath ./csrc/include)
VSRC_PATH = $(abspath ./vsrc)
SOC_HOME = $(abspath ../ysyxSoC)
NPC_VSRC = $(filter-out %/sram.v %/uart.v %/axi_err_slave.v, $(shell find $(VSRC_PATH) -name "*.v"))
CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES = $(shell find $(abspath ./csrc) -name "*.c")

ifeq ($(SIM_ENV),npc)
  TOPNAME = npc_sim_top
  MDIR = $(abspath ./obj_dir_npc)
  VERILOG_SOURCES = $(NPC_VSRC) $(abspath ./sim/npc_sim_top.v)
  SOURCES = $(C_SOURCES) $(CPP_SOURCES)
  ENV_VFLAGS = -DNPC_SIM
  ENV_CFLAGS = -DNPC_SIM
  ENV_LDFLAGS =
  SIM_DEPS =
else
  TOPNAME = ysyxSoCFull
  MDIR = $(abspath ./obj_dir)
  export NVBOARD_HOME ?= $(abspath ../nvboard)
  include $(NVBOARD_HOME)/scripts/nvboard.mk
  NXDC_FILES = constr/${TOPNAME}.nxdc
  SRC_AUTO_BIND = $(abspath ./obj_dir/auto_bind.cpp)
  SOC_VSRC = $(SOC_HOME)/build/ysyxSoCFull.v $(shell find $(SOC_HOME)/perip -name "*.v")
  VERILOG_SOURCES = $(NPC_VSRC) $(SOC_VSRC)
  SOURCES = $(C_SOURCES) $(CPP_SOURCES) $(SRC_AUTO_BIND)
  ENV_VFLAGS = -I$(SOC_HOME)/perip/uart16550/rtl -I$(SOC_HOME)/perip/spi/rtl
  ENV_CFLAGS =
  ENV_LDFLAGS = $(NVBOARD_ARCHIVE)
  SIM_DEPS = $(NVBOARD_ARCHIVE)
endif

MAKEFLAGS += -s

SRC_AUTO_BIND = $(abspath ./obj_dir/auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	@mkdir -p $(dir $@)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@

NEMU_HOME ?= $(abspath ../nemu)
NEMU_SO = $(NEMU_HOME)/build/riscv32-nemu-interpreter-so

VERILATOR = verilator

ICACHE_OFFSET_WIDTH ?= 4
ICACHE_INDEX_WIDTH  ?= 4
ICACHE_VFLAGS = -DICACHE_OFFSET_WIDTH=$(ICACHE_OFFSET_WIDTH) -DICACHE_INDEX_WIDTH=$(ICACHE_INDEX_WIDTH)

VERILATOR_FLAGS += --cc --exe --trace --assert -O3 -Wno-fatal \
	--timescale "1ns/1ns" --no-timing --autoflush \
	--build -j 4 \
	--x-assign fast --x-initial fast \
	--Mdir $(MDIR) \
	-I$(VSRC_PATH) \
	$(ENV_VFLAGS) $(ICACHE_VFLAGS) \
	$(addprefix -I, $(INC_PATH)) \
	-CFLAGS "$(addprefix -I, $(INC_PATH)) -DNEMU_SO_PATH='\"$(NEMU_SO)\"' $(ENV_CFLAGS)" \
	-LDFLAGS "$(ENV_LDFLAGS) -lreadline -lcapstone -ldl $(LDFLAGS)"

IMG ?= 
ARGS ?= 

PERF_SCALE ?= train
TRACE_FILE ?=
MTRACE_FILE ?=
BTRACE_FILE ?=
PERF_TRACE_ARG  = $(if $(TRACE_FILE),-t $(abspath $(TRACE_FILE)),)
PERF_MTRACE_ARG = $(if $(MTRACE_FILE),-m $(abspath $(MTRACE_FILE)),)
PERF_BTRACE_ARG = $(if $(BTRACE_FILE),-B $(abspath $(BTRACE_FILE)),)
perf:
	$(if $(TRACE_FILE),@mkdir -p $(dir $(abspath $(TRACE_FILE))),)
	$(if $(MTRACE_FILE),@mkdir -p $(dir $(abspath $(MTRACE_FILE))),)
	$(if $(BTRACE_FILE),@mkdir -p $(dir $(abspath $(BTRACE_FILE))),)
	$(MAKE) -C $(abspath ../am-kernels/benchmarks/microbench) ARCH=riscv32e-ysyxsoc \
  mainargs=$(PERF_SCALE) ARGS="-b $(PERF_TRACE_ARG) $(PERF_MTRACE_ARG) $(PERF_BTRACE_ARG)" run
all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(SOURCES) $(SIM_DEPS)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@echo "+ BUILD obj_dir/V$(TOPNAME)" 
	@$(VERILATOR) $(VERILATOR_FLAGS) $(VERILOG_SOURCES) $(SOURCES) --top-module $(TOPNAME)

run: sim
		$(MDIR)/V$(TOPNAME) $(ARGS) $(IMG)
#@echo "Write this Makefile by your self."

clean:
	rm -rf obj_dir
	rm -f  *.vcd 
	rm -rf obj_dir_npc
	
include ../Makefile
