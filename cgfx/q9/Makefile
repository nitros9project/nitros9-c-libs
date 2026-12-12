# Build from the cgfx/q9 directory. Q9_ROOT contains Q9-OS and Q9-Tools.
Q9_ROOT ?= $(abspath ../../../../Q9)
KERNEL ?= $(Q9_ROOT)/Q9-OS/kernel/kernel_arm64
TOOLS ?= $(Q9_ROOT)/Q9-Tools/ports/arm64/include
OUT ?= build
Q9_CC ?= clang
Q9_AR ?= $(or $(shell command -v llvm-ar),$(wildcard /opt/homebrew/opt/llvm/bin/llvm-ar),llvm-ar)
Q9_FLAGS ?= --target=aarch64-none-elf -mcpu=cortex-a72 -mgeneral-regs-only -mstrict-align -ffixed-x28 -D__Q9_ARM64__=1
HOST_CC ?= cc
WARN = -std=c11 -Wall -Wextra -Werror -Wmissing-prototypes
INC = -I$(OUT)/include -I../portable -I$(TOOLS)
PORTABLE = $(wildcard ../portable/*.c)
OBJECTS = $(addprefix $(OUT)/,$(notdir $(PORTABLE:.c=.o))) $(OUT)/extended.o $(OUT)/runtime.o
HEADERS = $(OUT)/include/cgfx.h $(OUT)/include/cgfx/extended.h ../portable/packet.h
vpath %.c ../portable
.PHONY: all test
all: $(OUT)/libcgfx.a

$(OUT)/include/cgfx.h: header.py ../include/cgfx.h ../../c3/cgfx_names.json $(PORTABLE)
	mkdir -p $(@D)
	python3 header.py $@

$(OUT)/include/cgfx/extended.h: include/cgfx/extended.h
	mkdir -p $(@D)
	cp $< $@

$(OUT)/%.o: %.c $(HEADERS)
	$(Q9_CC) $(Q9_FLAGS) $(WARN) $(INC) -I$(KERNEL) -Oz -ffreestanding -fno-builtin \
	    -fno-stack-protector -fpie -fvisibility=hidden -fno-jump-tables -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

$(OUT)/libcgfx.a: $(OBJECTS)
	$(Q9_AR) rcs $@ $^

$(OUT)/fixture.h: ../../c3/tests/parity-cgfx.c
	mkdir -p $(@D)
	sed -n '/^static char expected\[\]/,/^};/p' $< > $@

test: $(HEADERS) $(OUT)/fixture.h
	$(HOST_CC) $(WARN) $(INC) -I$(OUT) -Itests -fsanitize=address,undefined \
	    $(PORTABLE) extended.c runtime.c tests/packets.c -o $(OUT)/packets
	$(OUT)/packets
