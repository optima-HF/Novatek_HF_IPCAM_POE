# Source release standalone build
#
# Host (x86) verification demos:
# make clean && make HOST=1
#
# Cross-build for IPC (ARM), link vfware platform OpenSSL:
# make clean && make CROSS=arm-ca32-linux-uclibcgnueabihf- \
# VFWARE_PLATFORM=../vfware/Build/Platform/IPC_NT98533
#
# When integrated under /home/share/ljx/nova:
# cd source_release_v1.0 && make HOST=1

ROOT := $(CURDIR)
BUILD_DIR := $(ROOT)/build
OUT_DIR := $(BUILD_DIR)/out
OBJ_DIR := $(BUILD_DIR)/obj

INC_DIRS := -I$(ROOT)/src/json -I$(ROOT)/include -I$(ROOT)/include/PAL -I$(BUILD_DIR)/port \
 -I$(ROOT)/src/md5

CFLAGS += -Wall -Wextra -O2 -fPIC -DSOURCE_STANDALONE_BUILD -DREC_MUTEX=1
CFLAGS += $(INC_DIRS)
LDFLAGS +=

OPENSSL_INC ?= ../vfware/Include

ifeq ($(HOST),1)
 CC ?= gcc
 CXX ?= g++
 AR ?= ar
 CFLAGS += -pthread
 LDFLAGS += -lcrypto -lssl -pthread
else ifneq ($(CROSS),)
 CC := $(CROSS)gcc
 CXX := $(CROSS)g++
 AR := $(CROSS)ar
 CFLAGS += -pthread -I$(OPENSSL_INC)
 ifneq ($(VFWARE_PLATFORM),)
 LDFLAGS += -L$(VFWARE_PLATFORM) -lcrypto -pthread
 else
 $(warning VFWARE_PLATFORM not set; verify_sign_demo may fail to link)
 LDFLAGS += -lcrypto -pthread
 endif
else
 CC ?= gcc
 CXX ?= g++
 AR ?= ar
 CFLAGS += -pthread
 LDFLAGS += -lcrypto -lssl -pthread
endif

LIB_SRCS := \
	src/md5/md5.c \
	src/json/cJSON.c \
	src/aes/Rijndael.c \
	src/aes/Daemon_Rijndael.c \
	src/mutex/mutex.c \
	src/rsa/verify_sign.c

LIB_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(LIB_SRCS))

DEMOS := md5_demo aes_demo mutex_demo verify_sign_demo

.PHONY: all clean demos lib

all: lib demos

lib: $(OUT_DIR)/libsource_release.a

demos: $(addprefix $(OUT_DIR)/,$(DEMOS))

$(OUT_DIR)/libsource_release.a: $(LIB_OBJS)
	@mkdir -p $(OUT_DIR)
	$(AR) rcs $@ $^

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DUSE_OPENSSL -c $< -o $@

$(OUT_DIR)/md5_demo: $(OUT_DIR)/libsource_release.a build/demo/md5_demo.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) build/demo/md5_demo.c -o $@ $(OUT_DIR)/libsource_release.a

$(OUT_DIR)/aes_demo: $(OUT_DIR)/libsource_release.a build/demo/aes_demo.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) build/demo/aes_demo.c -o $@ $(OUT_DIR)/libsource_release.a

$(OUT_DIR)/mutex_demo: $(OUT_DIR)/libsource_release.a build/demo/mutex_demo.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) build/demo/mutex_demo.c -o $@ $(OUT_DIR)/libsource_release.a $(LDFLAGS)

$(OUT_DIR)/verify_sign_demo: $(OUT_DIR)/libsource_release.a
	@mkdir -p $(OUT_DIR)
	@echo "verify_sign is included in libsource_release.a (USE_OPENSSL)"
	@echo "Link your firmware with -lsource_release -lcrypto"

clean:
	rm -rf $(BUILD_DIR)/out $(BUILD_DIR)/obj

test: all
	$(OUT_DIR)/md5_demo
	$(OUT_DIR)/aes_demo
	$(OUT_DIR)/mutex_demo
