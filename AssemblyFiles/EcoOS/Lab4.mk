# Общие параметры трёх проектов Eco.Lab4 для Linux x86_64.
ROOT := $(abspath ../../../..)
ECO_TOOLCHAIN ?= $(ROOT)/../Eco.Lab4-deps/toolchains
ECO_FRAMEWORK ?= $(ROOT)/../Eco.Lab4-deps/Eco.Framework
CROSS := $(ECO_TOOLCHAIN)/xpack-aarch64-none-elf-gcc-13.2.1-1.1/bin/aarch64-none-elf-
CC := $(CROSS)gcc
AR := $(CROSS)ar
OBJCOPY := $(CROSS)objcopy
OBJDUMP := $(CROSS)objdump
NM := $(CROSS)nm

TARGET ?= 1
DEBUG ?= 0
ifneq ($(TARGET),1)
$(error Eco OS Lab4 uses static components (TARGET=1))
endif
CONFIG := $(if $(filter 1,$(DEBUG)),StaticDebug,StaticRelease)
BUILD := BuildFiles/EcoOS/arm64-v8a/$(CONFIG)
OUT := ../../../$(BUILD)
SRC := ../../../SourceFiles
CPU := -mcpu=cortex-a53 -mstrict-align -mno-outline-atomics
CPPFLAGS := -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY \
    -I../../../HeaderFiles -I../../../SharedFiles \
    -I$(ROOT)/Eco.TaskScheduler1Lab/SharedFiles \
    -I$(ROOT)/Eco.Mutex1Lab/SharedFiles \
    $(foreach dir,Core1 InterfaceBus1 MemoryManager1 Mutex1 IPCC.Mailbox1 VFB1,\
        -I$(ECO_FRAMEWORK)/Eco.$(dir)/SharedFiles)
CFLAGS := $(CPU) -std=gnu89 -Wall -Wextra -ffreestanding -fno-builtin \
    -fno-stack-protector -fno-asynchronous-unwind-tables -fno-strict-aliasing \
    -fno-tree-loop-vectorize -fno-tree-slp-vectorize \
    $(if $(filter 1,$(DEBUG)),-Og -g,-O2)

OBJECTS := $(addprefix $(OUT)/,$(OBJECTS))
.DEFAULT_GOAL := all
.PHONY: all clean

$(OUT)/%.o: $(SRC)/%.c Makefile $(ROOT)/AssemblyFiles/EcoOS/Lab4.mk
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(OUT)/%.o: $(SRC)/%.S Makefile $(ROOT)/AssemblyFiles/EcoOS/Lab4.mk
	@mkdir -p $(@D)
	$(CC) $(CPU) -c $< -o $@

ifdef CID
LIB := $(OUT)/lib$(CID).a
all: $(LIB)
$(LIB): $(OBJECTS)
	$(AR) rcs $@ $^
endif

clean::
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) $(LIB)

-include $(OBJECTS:.o=.d)
