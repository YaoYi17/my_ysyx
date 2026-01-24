TOPNAME = TOPNAME
NXDC_FILES = constr/${TOPNAME}.nxdc
INC_PATH = $(abspath ./vscr)

VERILOG_SOURCES = $(shell find $(abspath ./vscr) -name "*.v")
CPP_SOURCES = $(shell find $(abspath ./csrc) -name "*.cpp")

VERILATOR = VERILATOR
VERILATOR_FLAGS += -Wall --cc --exe --trace\
	-I$(INC_PATH) --build -j 4\
	--Mdir $(abspath ./obj_dir)



all:sim
#@echo "Write this Makefile by your self."

sim:$(VERILOG_SOURCES) $(CPP_SOURCES)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!

	$(VERILATOR) $(VERILATOR_FLAGS) $(VERILOG_SOURCES) $(CPP_SOURCES) --top-module $(TOPNAME)

	$(abspath ./obj_dir/V$(TOPNAME))
#@echo "Write this Makefile by your self."

clean:
	rm -rf obj_dir

include ../Makefile
