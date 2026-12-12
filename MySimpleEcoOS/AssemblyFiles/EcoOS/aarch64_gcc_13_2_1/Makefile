OBJECTS := MySimpleEcoOS.o entry.o
include ../../../../AssemblyFiles/EcoOS/Lab4.mk

ASSEMBLY := AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
FRAMEWORK_LIB := BuildFiles/EcoOS/arm64-v8a/StaticRelease
LIBS := $(ROOT)/Eco.Mutex1Lab/$(BUILD)/lib2F48BBCBE4884CC08ECFC45990017215.a \
    $(ROOT)/Eco.TaskScheduler1Lab/$(BUILD)/lib902ABA722D34417BB714322CC761620F.a \
    $(ECO_FRAMEWORK)/Eco.InterfaceBus1/$(FRAMEWORK_LIB)/lib00000000000000000000000042757331.a \
    $(ECO_FRAMEWORK)/Eco.MemoryManager1/$(FRAMEWORK_LIB)/lib0000000000000000000000004D656D31.a \
    $(ECO_FRAMEWORK)/Eco.IPCC.Mailbox1/$(FRAMEWORK_LIB)/libF10BC39A4F2143CF8A1E104650A2C302.a \
    $(ECO_FRAMEWORK)/Eco.VFB1/$(FRAMEWORK_LIB)/lib939B1DCDB6404F7D9C072291AF252188.a

.PHONY: Pi3-64 Eco.Mutex1Lab Eco.TaskScheduler1Lab
all: Pi3-64
Pi3-64: kernel8.img kernel.list

Eco.Mutex1Lab Eco.TaskScheduler1Lab:
	$(MAKE) -C $(ROOT)/$@/$(ASSEMBLY)

kernel.elf: $(OBJECTS) startup.ld Eco.Mutex1Lab Eco.TaskScheduler1Lab
	$(CC) $(CPU) -nostdlib -nostartfiles -static -Wl,-T,startup.ld,-Map,kernel.map \
	    -o $@ $(OBJECTS) -Wl,--start-group $(LIBS) -Wl,--end-group
	@test -z "$$($(NM) -u $@)"

kernel8.img: kernel.elf
	$(OBJCOPY) -O binary $< $@

kernel.list: kernel.elf
	$(OBJDUMP) -d $< > $@

clean::
	$(MAKE) -C $(ROOT)/Eco.Mutex1Lab/$(ASSEMBLY) clean
	$(MAKE) -C $(ROOT)/Eco.TaskScheduler1Lab/$(ASSEMBLY) clean
	$(RM) kernel.elf kernel8.img kernel.list kernel.map qemu.log
