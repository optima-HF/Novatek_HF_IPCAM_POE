#svn_test=$(shell ${SRCROOT}/Build/GetSvnInfo.sh)
#VISIONDIGI_SVN_URL="$(shell svn info ${SRCROOT} | awk '{if (NR==2) print $2}')"
#VISIONDIGI_SVN_VERSION="$(shell svn info ${SRCROOT} | awk '{if (NR==5) print $2}')"
#VISIONDIGI_SVN_URL:=$(shell ${SRCROOT}/Build/GetSvnInfo.sh ${SRCROOT} "svnurl")
#VISIONDIGI_SVN_VERSION:=$(shell ${SRCROOT}/Build/GetSvnInfo.sh ${SRCROOT} "svnversion")
#CFLAGS += -DVISIONDIGI_SVN_VERSION=\"$(VISIONDIGI_SVN_VERSION).\" -DVISIONDIGI_SVN_URL=\"$(VISIONDIGI_SVN_URL).\"

#VISONDIGI_SVN_INFO="$(shell svn info ${SRCROOT})"
#CFLAGS += -DVISONDIGI_SVN_INFO=\"$(VISONDIGI_SVN_INFO).\"


# -lmcheck -fsanitize=address  -fsanitize=undefined  -O1 
CFLAGS_RELEASE= -Os -O1 
# -D_GLIBCXX_DEBUG 
CFLAGS_DEBUG= -g -O2
LFLAGS_DEBUG = $(LDLIBS)
#
ifndef DIST
DIST := $(TARGETDIR)/vfware
endif

ifeq ($(debug),1)
CFLAGS += -DVFWARE_DEBUG
CFLAGS += -DDEBUG
#.d.d-g
CFLAGS_RELEASE := $(CFLAGS)
CFLAGS += $(CFLAGS_DEBUG)
INTERMEDIATEDIR := $(INTERMEDIATEDIR)_debug
DIST := $(TARGETDIR)/debug/vfware
#LFLAGS := $(LFLAGS_DEBUG)
else
CFLAGS_RELEASE += $(CFLAGS)
CFLAGS := $(CFLAGS_RELEASE)
endif

SRCS_gbl_existing := $(foreach f,$(SRCS_gbl),$(wildcard $(f)))
TMPOBJS_gbl = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_gbl_existing))
OBJS_gbl = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_gbl))

TMPOBJS_sys = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_sys))
OBJS_sys = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_sys))

TMPOBJS_dev = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_dev))
OBJS_dev = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_dev))

TMPOBJS_fun = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_fun))
OBJS_fun = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_fun))

TMPOBJS_net = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_net))
OBJS_net = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_net))

TMPOBJS_config = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_config))
OBJS_config = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_config))

ifdef SUPPORT_RTSP
TMPOBJS_rtsp= $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_Rtsp))
OBJS_rtsp = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_rtsp))
endif

ifdef ONVIFNEW
TMPOPJS_onvifnew =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_onvif))
OBJS_onvifnew = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_onvifnew))
endif

ifdef NEWWEB
TMPOPJS_websocket =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_websocket))
OBJS_websocket = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_websocket))
endif

OBJS := $(OBJS_gbl) $(OBJS_config) $(OBJS_sys) $(OBJS_dev) $(OBJS_fun) $(OBJS_net) $(OBJS_rtsp)

OBJD := $(patsubst %.o, %.d, $(OBJS))
LIBAPP := $(INTERMEDIATEDIR)/libapp.a

LIBAPP_gbl := $(INTERMEDIATEDIR)/libgbl.a
LIBAPP_sys := $(PLATFORMDIR)/libsys.a
LIBAPP_dev := $(PLATFORMDIR)/libdev.a
LIBAPP_fun := $(PLATFORMDIR)/libfun.a
LIBAPP_net := $(PLATFORMDIR)/libnet.a
LIBAPP_config := $(PLATFORMDIR)/libconfig.a

LIBAPP_rtsp := $(PLATFORMDIR)/librtsp.a
LIBAPP_onvifnew := $(PLATFORMDIR)/libonvifnew.a
LIBAPP_websocket := $(PLATFORMDIR)/libwebsocket.a

# HiFocus application bundle (same layout as hf-ipcam libpak.a)
LIBAPP_pakLib := $(PLATFORMDIR)/libpak.a
LIBAPP_SUM := $(LIBAPP_pakLib)

PAK_LIB_OBJS := $(OBJS_sys) $(OBJS_dev) $(OBJS_fun) $(OBJS_net) $(OBJS_config)
ifdef SUPPORT_RTSP
PAK_LIB_OBJS += $(OBJS_rtsp)
endif
ifdef ONVIFNEW
PAK_LIB_OBJS += $(OBJS_onvifnew)
endif
ifdef NEWWEB
PAK_LIB_OBJS += $(OBJS_websocket)
endif

ifneq (,$(wildcard $(SRCROOT)/Main/Main.cpp))
DIST_LINK_OBJS := $(OBJS_gbl) $(LIBAPP_SUM)
else
DIST_LINK_OBJS := $(LIBAPP_SUM)
endif

CLDFLAGS+= -O2 -fstack-protector -ffunction-sections -fdata-sections -no-pie -Wl,--gc-sections -Xlinker -z -Xlinker noexecstack -Xlinker -z -Xlinker relro -Xlinker -z -Xlinker now
# libpak.a is built with -no-pie; do not use -fPIE/-pie here

all: PreBuild $(DIST)
	@echo dist: $(DIST)
	@echo "link: $(DIST_LINK_OBJS)"
$(INTERMEDIATEDIR):
	@mkdir -p $(INTERMEDIATEDIR)


$(DIST): $(DIST_LINK_OBJS) $(LDLIBS) $(COMLIBS)
	@mkdir -p $(dir $@)
	@mkdir -p $(TARGETDIR)
	$(CPP) $(CFLAGS) $(CLDFLAGS) -o $@ -Wl,--start-group $+ -Wl,--end-group $(LFLAGS) $(LDLIBSO)


ifneq ($(debug),1)
	cp ../../demo/$(OEM_VENDOR)/vfware ../../demo/$(OEM_VENDOR)/ipcam_dbug
	$(STRIP) $(DIST)
endif
ifneq ($(debug),1)
	cp ../../demo/$(OEM_VENDOR)/vfware ../../demo/$(OEM_VENDOR)/ipcam
else
	@echo "debug build: $(DIST)"
endif

$(INTERMEDIATEDIR)/%.o:$(SRCROOT)/%.c
	@mkdir -p $(dir $@)
	$(CC)  -c $(CFLAGS) $(CLDFLAGS) $< -o $@

$(INTERMEDIATEDIR)/%.o:$(SRCROOT)/%.cpp
	@mkdir -p $(dir $@)
	$(CPP)  -c $(CFLAGS) $(CLDFLAGS) $< -o $@

$(INTERMEDIATEDIR)/%.d:$(SRCROOT)/%.c
	@mkdir -p $(dir $@)
	@rm -f $@
	$(CC)  $(CFLAGS_RELEASE) $(CLDFLAGS) -MM -MD -c $< -o $@
	@sed 's/.*\.o/$(subst /,\/, $(dir $@))&/g' $@ >$@.tmp
	@mv $@.tmp $@

$(INTERMEDIATEDIR)/%.d:$(SRCROOT)/%.cpp
	@mkdir -p $(dir $@)
	@rm -f $@
	$(CPP)  $(CFLAGS_RELEASE) $(CLDFLAGS)  -MM -MD -c $< -o $@
	@sed 's/.*\.o/$(subst /,\/, $(dir $@))&/g' $@ >$@.tmp
	@mv $@.tmp $@

ifneq ($(MAKECMDGOALS), clean)
sinclude $(OBJD)
endif

print:
	@echo $(INTERMEDIATEDIR)
	@echo $(TARGETDIR)
	@echo $(DIST)
	@echo "########OBJS_gbl#################"
	@echo $(OBJS_gbl)
	@echo "########LIBAPP_SUM#################"
	@echo $(LIBAPP_SUM)
	@echo "########LDLIBS#################"
	@echo $(LDLIBS)
	@echo "########COMLIBS#################"
	@echo $(COMLIBS)
	@echo "########LIBAPP_sys#################"
	@echo $(LIBAPP_sys)
	@echo "########LFLAGS#################"
	@echo $(LFLAGS)
	@echo "########CFLAGS#################"
	@echo $(CFLAGS)
	@echo "##############################"
DBG_PATHNAME = $(TARGETDIR)/ch
dbg: $(DIST)
	cp -f $(DIST) $(DBG_PATHNAME)

clean:
	find $(INTERMEDIATEDIR)/ -type f -name 'core' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*tags*' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*.bak' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*~' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*.o' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '.depend' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*.a' -print | xargs rm -f
	find $(INTERMEDIATEDIR)/ -type f -name '*.d' -print | xargs rm -f
	find $(TARGETDIR)/ -type f -name 'vfware' -print | xargs rm -f
	rm -rf $(TARGETDIR)/lib
#
# include dependency files if they exist
#
PreBuild:

pakLib: $(PAK_LIB_OBJS)
	$(AR) crus $(LIBAPP_pakLib) $^
	@echo "Built $(LIBAPP_pakLib)"

lib: $(LIBAPP_pakLib)

app: $(OBJS)
	$(AR) crus $@ $(OBJS)

# libpak.a (hf-ipcam style)

sys: $(OBJS_sys)
	$(AR) crus $(LIBAPP_sys) $^

dev: $(OBJS_dev)
	$(AR) crus $(LIBAPP_dev) $^

fun: $(OBJS_fun)
	$(AR) crus $(LIBAPP_fun) $^

net: $(OBJS_net)
	$(AR) crus $(LIBAPP_net) $^
	
config: $(OBJS_config)
	$(AR) crus $(LIBAPP_config) $^
onvifnew: $(OBJS_onvifnew)
	$(AR) crus $(LIBAPP_onvifnew) $^

rtsp: $(OBJS_rtsp)
	$(AR) crus $(LIBAPP_rtsp) $^

websocket:$(OBJS_websocket)
	$(AR) crus $(LIBAPP_websocket) $^

lib : rtsp sys dev fun net config $(OBJD)
	
clean_all_lib : 
	rm -f $(OBJD)
	rm -f $(LIBAPP_gbl)
	rm -f $(LIBAPP_sys) 
	rm -f $(LIBAPP_dev) 
	rm -f $(LIBAPP_fun) 
	rm -f $(LIBAPP_net) 
	rm -f $(LIBAPP_config)	
	rm -f $(LIBAPP_onvifnew)
	rm -f $(LIBAPP_rtsp)
	rm -f $(LIBAPP_websocket)
                
                
