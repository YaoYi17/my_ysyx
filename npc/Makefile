SIM_ENV ?= soc
INC_PATH = $(abspath ./csrc/include)
VSRC_PATH = $(abspath ./vsrc)
SOC_HOME = $(abspath ../ysyxSoC)
NPC_HDRS = $(VSRC_PATH)/defines.v $(VSRC_PATH)/dpi.vh
NPC_VSRC = $(sort $(filter-out %/defines.v %/sram.v %/uart.v %/axi_err_slave.v, $(shell find $(VSRC_PATH) -name "*.v")))
CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")
C_SOURCES = $(shell find $(abspath ./csrc) -name "*.c")
BUILD_DIR = $(abspath ./build)
TARGET_V  = $(BUILD_DIR)/ysyx_25110285.v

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
ICACHE_INDEX_WIDTH  ?= 3
ICACHE_VFLAGS = -Dysyx_25110285_ICACHE_OFFSET_WIDTH=$(ICACHE_OFFSET_WIDTH) -Dysyx_25110285_ICACHE_INDEX_WIDTH=$(ICACHE_INDEX_WIDTH)

# Capstone 为可选依赖：CI 容器可能没有安装 libcapstone-dev
HAS_CAPSTONE ?= $(shell test -f /usr/include/capstone/capstone.h && echo 1 || echo 0)
ifeq ($(HAS_CAPSTONE),1)
  CAPSTONE_CFLAGS  = -DENABLE_CAPSTONE
  CAPSTONE_LDFLAGS = -lcapstone
endif

# 波形默认关闭：需要时用 make WAVE=1 ... 重新编译
WAVE ?= 0
ifeq ($(WAVE),1)
  WAVE_VFLAGS = --trace
  WAVE_CFLAGS = -DENABLE_WAVE
endif

# 性能统计默认关闭：需要时用 make PERF=1 ... 重新编译
PERF ?= 0
ifeq ($(PERF),1)
  PERF_VFLAGS = -DNPC_PERF
  PERF_CFLAGS = -DNPC_PERF
endif

VERILATOR_FLAGS += --cc --exe $(WAVE_VFLAGS) --assert -O3 -Wno-fatal -DNPC_DPI \
	--timescale "1ns/1ns" --no-timing --autoflush \
	--build -j 4 \
	--x-assign fast --x-initial fast \
	--Mdir $(MDIR) \
	-I$(VSRC_PATH) \
	$(ENV_VFLAGS) $(ICACHE_VFLAGS) $(PERF_VFLAGS) \
	$(addprefix -I, $(INC_PATH)) \
	-CFLAGS "$(addprefix -I, $(INC_PATH)) -DNEMU_SO_PATH='\"$(NEMU_SO)\"' $(ENV_CFLAGS) $(CAPSTONE_CFLAGS) $(WAVE_CFLAGS) $(PERF_CFLAGS)" \
	-LDFLAGS "$(ENV_LDFLAGS) $(CAPSTONE_LDFLAGS) -lreadline -ldl $(LDFLAGS)"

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

verilog: $(TARGET_V)
$(TARGET_V): $(NPC_HDRS) $(NPC_VSRC)
	@mkdir -p $(BUILD_DIR)
	{ \
		cat $(VSRC_PATH)/defines.v; echo ""; \
		cat $(VSRC_PATH)/dpi.vh; echo ""; \
		for f in $(NPC_VSRC); do \
			sed '/^[[:space:]]*`include[[:space:]]*"/d' "$$f"; \
			echo ""; \
		done; \
	} > $@

IVERILOG_HEX     = $(BUILD_DIR)/prog.hex
IVERILOG_RTL_VVP = $(BUILD_DIR)/sim_rtl.vvp
IVERILOG_NET_VVP = $(BUILD_DIR)/sim_netlist.vvp
NETLIST ?=
CELLS   ?=
sim-iverilog: $(TARGET_V)
	@test -n "$(IMG)" || (echo "Error: IMG is not set"; exit 1)
	@mkdir -p $(BUILD_DIR)
	od -An -tx1 -v $(IMG) > $(IVERILOG_HEX)
	printf ' 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n' >> $(IVERILOG_HEX)
	iverilog -g2012 -s npc_sim_top_iverilog -o $(IVERILOG_RTL_VVP) \
		$(TARGET_V) $(abspath ./sim/npc_sim_top_iverilog.v)
	vvp $(IVERILOG_RTL_VVP) +HEX=$(IVERILOG_HEX)
sim-iverilog-netlist:
	@test -n "$(IMG)" || (echo "Error: IMG is not set"; exit 1)
	@test -n "$(NETLIST)" || (echo "Error: NETLIST is not set"; exit 1)
	@test -n "$(CELLS)" || (echo "Error: CELLS is not set"; exit 1)
	@mkdir -p $(BUILD_DIR)
	od -An -tx1 -v $(IMG) > $(IVERILOG_HEX)
	printf ' 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n' >> $(IVERILOG_HEX)
	iverilog -g2012 -Dfunctional -s npc_sim_top_netlist -o $(IVERILOG_NET_VVP) \
		$(abspath ./sim/npc_sim_top_netlist.v) $(NETLIST) $(CELLS)
	vvp $(IVERILOG_NET_VVP) +HEX=$(IVERILOG_HEX)

sim:$(VERILOG_SOURCES) $(NPC_HDRS) $(SOURCES) $(SIM_DEPS)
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
	rm -rf build
	
include ../Makefile

.PHONY: all sim run clean verilog sim-iverilog sim-iverilog-netlist
