# Standalone Wii homebrew, not a System Menu patch or IOS module.
# Build with devkitPro devkitPPC/libogc: make
ifeq ($(strip $(DEVKITPPC)),)
$(error DEVKITPPC is not set)
endif
include $(DEVKITPPC)/wii_rules
export LD := $(CC)
BUILD := build
ifneq ($(notdir $(CURDIR)),$(BUILD))
TARGET := ra-home
BUILD := build
SOURCES := source
DATA :=
INCLUDES :=
LIBS := -lfat -lwiiuse -lbte -logc -lm
CFLAGS := -g -O2 -Wall -Wextra -Werror -DGEKKO -I$(CURDIR)/source -I$(LIBOGC_INC) $(MACHDEP)
LDFLAGS := -g $(MACHDEP) -Wl,-Map,$(notdir $@).map
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
ASFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.S)))
OFILES := $(CFILES:.c=.o) $(ASFILES:.S=.o)
export OUTPUT := $(CURDIR)/$(TARGET)
export VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) -I$(LIBOGC_INC)
export LIBPATHS := -L$(LIBOGC_LIB)
export OFILES
export LIBS
export LDFLAGS
export CFLAGS
export OUTPUT
.PHONY: all clean $(BUILD)
all: $(BUILD)
$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f ../Makefile
clean:
	@rm -rf $(BUILD) $(TARGET).elf $(TARGET).dol
else
DEPENDS := $(OFILES:.o=.d)
$(OUTPUT).dol: $(OUTPUT).elf
$(OUTPUT).elf: $(OFILES)
-include $(DEPENDS)
endif
