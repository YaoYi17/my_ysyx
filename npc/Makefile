TOPNAME = top
NXDC_FILES = constr/${TOPNAME}.nxdc
INC_PATH = $(abspath ./vsrc)

VERILOG_SOURCES = $(shell find $(abspath ./vsrc) -name "*.v")
CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")

VERILATOR = verilator
VERILATOR_FLAGS += -Wall -Wno-fatal --cc --exe --trace\
	-I/home/yao/ysyx-workbench/abstract-machine/am/include \
	-I$(INC_PATH) --build -j 4\
	-DARCH_H=\"arch/riscv.h\"\
	--Mdir $(abspath ./obj_dir)\

CXXFLAGS += \
    -I/home/yao/ysyx-workbench/abstract-machine/am/include \
    -DARCH_H=\"arch/riscv.h\"

IMG ?= sum.hex

all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(CPP_SOURCES)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!

	$(VERILATOR) $(VERILATOR_FLAGS) $(VERILOG_SOURCES) $(CPP_SOURCES) --top-module $(TOPNAME)

run: sim
		$(abspath ./obj_dir/V$(TOPNAME)) $(IMG)
#@echo "Write this Makefile by your self."

clean:
	rm -rf obj_dir
	rm -f  *.vcd 
include ../Makefile
