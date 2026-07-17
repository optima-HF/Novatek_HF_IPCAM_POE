
include ./config.make

ifndef PRODUCT_TYPE
$(error please define PRODUCT_TYPE in config.make)
endif

ifndef PLATTYPE
$(error please define PLATTYPE in config.make)
endif

ifndef OEM_VENDOR
	OEM_VENDOR=General
endif

ifndef SDK
$(error please define SDK in config.make)
endif

CFLAGS = -Wall -W
CFLAGS += -Wno-missing-field-initializers -Wno-unused-parameter -Wno-unused-variable
CFLAGS += -Wno-sign-compare
CFLAGS += -Wno-unused-value
#CFLAGS += -mcpu=cortex-a7 -mfloat-abi=hard -mfpu=neon-vfpv4 -fno-aggressive-loop-optimizations

PLATFORMDIR=$(SRCROOT)/Build/Platform/$(PRODUCT_TYPE)
#INTERMEDIATEDIR = $(SRCROOT)/demo/$(PRODUCT_TYPE)/$(OEM_VENDOR)/intermediate
#TARGETDIR = $(SRCROOT)/demo/$(PRODUCT_TYPE)/$(OEM_VENDOR)
INTERMEDIATEDIR = $(SRCROOT)/demo/$(OEM_VENDOR)/intermediate
TARGETDIR = $(SRCROOT)/demo/$(OEM_VENDOR)
ifndef LIBSDIR
LIBSDIR = $(SRCROOT)/Build/$(PRODUCT_TYPE)/Libs
endif

# header search paths
CFLAGS += -I$(SRCROOT)/Include
CFLAGS += -I$(SRCROOT)/Include/RTS_SDK

include $(PLATFORMDIR)/$(SDK)/SDK_lib.mak

ifeq ($(LIVECAM),ON)
ifeq ($(ZDK_VERSION),RELEASE)
LFLAGS = -lpthread -lrt -ldl -Xlinker "-(" $(LIBAPP_zdk) $(PLATFORMDIR)/ZDK_lib/RelVersion/libzdk_tcyun.a -Xlinker "-)"
else
LFLAGS = -lpthread -lrt -ldl -lm  -lstdc++ -Xlinker "-(" $(LIBAPP_zdk) $(PLATFORMDIR)/ZDK_lib/WjaVersion/libzdk2.a -Xlinker "-)"
endif
else
LFLAGS = -lpthread -lrt -ldl -lcrypt
endif

LDLIBS  = \
  $(LIBSDIR)/libhicap.a \
  $(LIBSDIR)/libdvr.a

LDLIBS += $(COMLIBS_HISI)

ifeq ($(COMTRANSPIC),ON)
	LDLIBS += $(PLATFORMDIR)/libjpeg.a
endif

# Zbar QR code library
ifeq ($(ZBARQRCODE_WIFI),ON)
	LDLIBS += $(PLATFORMDIR)/libzbar.a
endif

# RTL8723CU Bluetooth
ifeq ($(RTS_BLE_WIFI),ON)
	LDLIBS += $(PLATFORMDIR)/libble.a
endif

include $(PLATFORMDIR)/cpu
include $(SRCROOT)/Build/version
include $(SRCROOT)/Build/Modules.mak

sinclude $(SRCROOT)/Build/Rules.mak


