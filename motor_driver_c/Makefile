# ============================================================================
# HiSilicon 3065H motor driver library - portable Makefile
#
#   make            build the static library (libmotordrv.a) for the host
#   make demo       build and run the host-side simulation demo
#   make riscv      syntax-check the whole library for the rv32imfc target
#   make clean      remove build artifacts
#
# The control library (src/) is fully portable C99.  The host build links it
# against the simulation HAL in platform/host_sim/.  The on-target firmware
# should instead compile platform/hisi3065h/ together with the HiSilicon SDK.
# ============================================================================

CC       ?= gcc
AR       ?= ar
BUILD    := build

INCDIRS  := include/common include/mcs_share include/mcs_cmp \
            include/mcs_fan include/mcs_pfc include/interface
INCFLAGS := $(addprefix -I,$(INCDIRS))

CFLAGS   := -std=gnu99 -Wall -Wextra -Os $(INCFLAGS)

CORE_SRC := $(wildcard src/mcs_share/*.c) \
            $(wildcard src/mcs_cmp/*.c) \
            $(wildcard src/mcs_fan/*.c) \
            $(wildcard src/mcs_pfc/*.c) \
            $(wildcard src/interface/*.c)

SIM_SRC  := $(wildcard platform/host_sim/mcu_interface_sim.c)

CORE_OBJ := $(patsubst %.c,$(BUILD)/%.o,$(CORE_SRC))
SIM_OBJ  := $(patsubst %.c,$(BUILD)/%.o,$(SIM_SRC))

LIB      := $(BUILD)/libmotordrv.a
DEMO     := $(BUILD)/motor_demo

.PHONY: all demo riscv clean

all: $(LIB)

$(LIB): $(CORE_OBJ)
	@mkdir -p $(dir $@)
	$(AR) rcs $@ $^
	@echo "built $(LIB)"

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

demo: $(LIB) $(SIM_OBJ) $(BUILD)/platform/host_sim/demo_main.o
	$(CC) $(CFLAGS) $(BUILD)/platform/host_sim/demo_main.o $(SIM_OBJ) $(LIB) -lm -o $(DEMO)
	@echo "running $(DEMO):"
	@./$(DEMO)

$(BUILD)/platform/host_sim/demo_main.o: platform/host_sim/demo_main.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DMOTOR_DRIVER_HOST_DEMO=1 -c $< -o $@

# rv32imfc / ilp32f matches the ABI of the original precompiled library.
RISCV_CC ?= clang
riscv:
	@for f in $(CORE_SRC); do \
		$(RISCV_CC) --target=riscv32-unknown-elf -march=rv32imfc -mabi=ilp32f \
		  -ffreestanding -Wall -Os $(INCFLAGS) -fsyntax-only $$f || exit 1; \
	done
	@echo "rv32imfc syntax check passed"

clean:
	rm -rf $(BUILD)
