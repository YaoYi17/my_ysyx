AM_SRCS := riscv/ysyxsoc/start.S \
           riscv/ysyxsoc/trm.c \
           riscv/ysyxsoc/ioe.c \
           riscv/ysyxsoc/timer.c \
           riscv/npc/cte.c \
           riscv/npc/trap.S \
           platform/dummy/vme.c \
           platform/dummy/mpe.c \
           riscv/ysyxsoc/input.c \
           riscv/ysyxsoc/gpu.c

CFLAGS    += -Os -fdata-sections -ffunction-sections
LDSCRIPTS += $(AM_HOME)/scripts/ysyxsoc-linker.ld
LDFLAGS   += 
LDFLAGS   += --gc-sections -e _start

NEMU_SO = /home/yao/ysyx-workbench/nemu/build/riscv32-nemu-interpreter-so

MAINARGS_MAX_LEN = 64
MAINARGS_PLACEHOLDER = the_insert-arg_rule_in_Makefile_will_insert_mainargs_here
CFLAGS += -DMAINARGS_MAX_LEN=$(MAINARGS_MAX_LEN) -DMAINARGS_PLACEHOLDER=$(MAINARGS_PLACEHOLDER)
ARGS ?= 

insert-arg: image
	@python $(AM_HOME)/tools/insert-arg.py $(IMAGE).bin $(MAINARGS_MAX_LEN) $(MAINARGS_PLACEHOLDER) "$(mainargs)"

image: image-dep
	@$(OBJDUMP) -d $(IMAGE).elf > $(IMAGE).txt
	@echo + OBJCOPY "->" $(IMAGE_REL).bin
	@$(OBJCOPY) -S -O binary $(IMAGE).elf $(IMAGE).bin

NPC_HOME ?= $(AM_HOME)/../npc
#NPCFLAGS += -b

run: insert-arg
	$(MAKE) -C $(NPC_HOME) run ARGS="$(NPCFLAGS) $(ARGS)" IMG=$(IMAGE).bin

.PHONY: insert-arg
