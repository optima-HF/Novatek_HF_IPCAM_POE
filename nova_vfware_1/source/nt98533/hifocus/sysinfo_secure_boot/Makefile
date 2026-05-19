#ifeq ($(MAKEFILE_PARAM_FILE), )
#	MAKEFILE_PARAM_FILE:=$(PWD)/../Makefile.param
#	include $(MAKEFILE_PARAM_FILE)
#endif

PWD := $(shell pwd)
DEP_LIBA += $(PWD)/lib/libsysinfo.a
 
INC_FLAGS := -I$(PWD) -I$(PWD)/ko -I$(PWD)/lib
INC_FLAGS += -I$(PWD)/../include

CFLAGS := $(PLATFORM_CFLAGS) $(INC_FLAGS)
#LDFLAGS = -lpthread

SRC  := $(wildcard *.c)
HEAD := $(wildcard *.h)
BOJ  := $(SRC:%.c=%.o)
TARBIN  := $(SRC:%.c=%)

.PHONY : clean all

all:$(DEP_LIBA) $(TARBIN) $(SRC)
	cd $(PWD)/ko; make
	cd $(PWD)/ko; make

$(DEP_LIBA):
	@cd $(PWD)/lib; $(MAKE)

$(TARBIN): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< $(DEP_LIBA) -lpthread
	$(STRIP) $@

install:
#	@cp -avf $(TARBIN) $(ROOTFS_DIR)/rootfs/usr/bin

clean:
	@cd $(PWD)/lib; $(MAKE) clean
	@cd $(PWD)/ko; $(MAKE) clean
	@rm -f $(TARBIN)