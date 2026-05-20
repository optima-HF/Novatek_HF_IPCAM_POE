#ifeq ($(MAKEFILE_PARAM_FILE), )
#	MAKEFILE_PARAM_FILE:=$(PWD)/../../Makefile.param
#	include $(MAKEFILE_PARAM_FILE)
#endif

PWD := $(shell pwd)
SRC_ROOT :=$(PWD)
LIB_PATH = $(PWD)
TARGET = $(PWD)/libsysinfo.a
ARFLAG := -rcv

INC_FLAGS := -I$(PWD) -I$(PWD)/../ko
INC_FLAGS += -I$(PWD)/../../include

CFLAGS := $(PLATFORM_CFLAGS) $(INC_FLAGS)
#LDFLAGS = -lpthread

SRC  := $(wildcard *.c)
HEAD := $(wildcard *.h)
OBJ  := $(SRC:%.c=%.o)

.PHONY : clean all

all: $(OBJ) $(TARGET)
#	cp $(TARGET) ../../output
#	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(AR) $(ARFLAG) $(TARGET) $(OBJ)

clean:
	@rm -f $(OBJ) $(TARGET)
