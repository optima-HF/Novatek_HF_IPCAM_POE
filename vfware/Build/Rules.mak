#svn_test=$(shell ${SRCROOT}/Build/GetSvnInfo.sh)
#VISIONDIGI_SVN_URL="$(shell svn info ${SRCROOT} | awk '{if (NR==2) print $2}')"
#VISIONDIGI_SVN_VERSION="$(shell svn info ${SRCROOT} | awk '{if (NR==5) print $2}')"
#VISIONDIGI_SVN_URL:=$(shell ${SRCROOT}/Build/GetSvnInfo.sh ${SRCROOT} "svnurl")
#VISIONDIGI_SVN_VERSION:=$(shell ${SRCROOT}/Build/GetSvnInfo.sh ${SRCROOT} "svnversion")
#CFLAGS += -DVISIONDIGI_SVN_VERSION=\"$(VISIONDIGI_SVN_VERSION).\" -DVISIONDIGI_SVN_URL=\"$(VISIONDIGI_SVN_URL).\"

#VISONDIGI_SVN_INFO="$(shell svn info ${SRCROOT})"
#CFLAGS += -DVISONDIGI_SVN_INFO=\"$(VISONDIGI_SVN_INFO).\"


# -lmcheck -fsanitize=address  -fsanitize=undefined  -O1 
CFLAGS_RELEASE= -Os -O1 -g
# -D_GLIBCXX_DEBUG 
CFLAGS_DEBUG= -g -O0 -fno-omit-frame-pointer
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

TMPOBJS_gbl = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_gbl))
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

TMPOBJS_Slave = $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_Slave))
OBJS_Slave = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOBJS_Slave))

ifdef ONVIFNEW
TMPOPJS_onvifnew =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_onvif))
OBJS_onvifnew = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_onvifnew))
endif

ifdef NEWWEB
TMPOPJS_websocket =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_websocket))
OBJS_websocket = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_websocket))
endif

ifdef HSDP2P
TMPOPJS_hsdp2p =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_hsdp2p))
OBJS_hsdp2p = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_hsdp2p))
endif

ifdef JIUANYSCLOUD
TMPOPJS_jiuanys =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_jiuanys))
OBJS_jiuanys = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_jiuanys))
endif

ifdef EDMPCLOUD
TMPOPJS_edmp =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_edmp))
OBJS_edmp = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_edmp))
endif

ifdef TUTK
TMPOPJS_tutk =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_tutk))
OBJS_tutk = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_tutk))
endif

ifdef HDMPCLOUD
TMPOPJS_hdmp =  $(patsubst $(SRCROOT)/%.cpp, $(INTERMEDIATEDIR)/%.o, $(SRCS_hdmp))
OBJS_hdmp = $(patsubst $(SRCROOT)/%.c, $(INTERMEDIATEDIR)/%.o, $(TMPOPJS_hdmp))
endif

OBJS := $(OBJS_gbl) $(OBJS_config) $(OBJS_sys) $(OBJS_dev) $(OBJS_fun) $(OBJS_net) $(OBJS_rtsp) $(OBJS_goahead) $(OBJS_sdk)

OBJD := $(patsubst %.o, %.d, $(OBJS))
LIBAPP := $(INTERMEDIATEDIR)/libapp.a

LIBAPP_gbl := $(INTERMEDIATEDIR)/libgbl.a
LIBAPP_sys := $(INTERMEDIATEDIR)/libsys.a
LIBAPP_dev := $(INTERMEDIATEDIR)/libdev.a
LIBAPP_fun := $(INTERMEDIATEDIR)/libfun.a
LIBAPP_net := $(INTERMEDIATEDIR)/libnet.a
LIBAPP_config := $(INTERMEDIATEDIR)/libconfig.a

LIBAPP_rtsp := $(INTERMEDIATEDIR)/librtsp.a
LIBAPP_onvifnew := $(INTERMEDIATEDIR)/libonvifnew.a
LIBAPP_websocket := $(INTERMEDIATEDIR)/libwebsocket.a
LIBAPP_jiuanys := $(INTERMEDIATEDIR)/libjiuanys.a
LIBAPP_edmp := $(INTERMEDIATEDIR)/libedmp.a
LIBAPP_tutk := $(INTERMEDIATEDIR)/libtutk.a
LIBAPP_hsdp2p := $(INTERMEDIATEDIR)/libhsdp2p.a
LIBAPP_hdmp:= $(INTERMEDIATEDIR)/libhdmp.a
LIBAPP_SUM :=  $(LIBAPP_net) $(LIBAPP_dev) $(LIBAPP_fun) $(LIBAPP_dev) $(LIBAPP_net)
LIBAPP_SUM += $(LIBAPP_rtsp) $(LIBAPP_sys) $(LIBAPP_config) $(LIBAPP_onvifnew) $(LIBAPP_websocket)  $(LIBAPP_fun) $(LIBAPP_jiuanys)  $(LIBAPP_edmp) $(LIBAPP_tutk) $(LIBAPP_hsdp2p) $(LIBAPP_hdmp)


# libcurl.a  -fPIC PIE  R_ARM_MOVW_ABS_NC
CLDFLAGS+= -O2 -fstack-protector-strong -ffunction-sections -fdata-sections -no-pie -Wl,--gc-sections -Xlinker -z -Xlinker noexecstack -Xlinker -z -Xlinker relro -Xlinker -z -Xlinker now

#CLDFLAGS+= -O2 -fPIE -fstack-protector-strong -ffunction-sections -fdata-sections -pie -Wl,--gc-sections -Xlinker -z -Xlinker noexecstack -Xlinker -z -Xlinker relro -Xlinker -z -Xlinker now

#versin.o sofia
all: PreBuild rtsp sys dev fun net config onvifnew websocket jiuanys edmp tutk hsdp2p hdmp $(OBJD) $(DIST) $(slave)
	@echo dist: $(DIST)
	@echo slave: $(slave)
#	@echo SvnURL: $(VISIONDIGI_SVN_URL)
#	@echo SvnVersion: $(VISIONDIGI_SVN_VERSION)
	@rm -f $(INTERMEDIATEDIR)/System/Version.o
$(INTERMEDIATEDIR):
	@mkdir -p $(INTERMEDIATEDIR)


$(DIST): $(OBJS_gbl) $(LIBAPP_SUM) $(LDLIBS) $(COMLIBS) $(LIBAPP_sys) 
	@mkdir -p $(dir $@)
	@mkdir -p $(TARGETDIR)
	@echo here?

ifeq ($(PHONE_PROTOCL),LANGTAO)
	$(CPP) $(CFLAGS) $(CLDFLAGS) $(LIBSDIR)/libterminal.so -o $@ $+ $(LFLAGS);
else
	$(CPP) $(CFLAGS) $(CLDFLAGS) -o $@ -Wl,--start-group $+ -Wl,--end-group $(LFLAGS)  $(LDLIBSO);
endif


ifneq ($(debug),1)
	cp ../../demo/$(OEM_VENDOR)/vfware ../../demo/$(OEM_VENDOR)/ipcam_dbug
	$(STRIP) $(DIST)
endif
#Le0
ifneq ($(debug),1)
ifeq ($(PRODUCT_TYPE),IPC_S2L)
	cp ../../demo/$(OEM_VENDOR)/vfware ipcam
	zip ipcam.zip ipcam
	mv ipcam.zip /nfsroot/$(OEM_VENDOR)/ -f
	mv ipcam /nfsroot/$(OEM_VENDOR)/vfware -f
else
	echo finish
	cp ../../demo/$(OEM_VENDOR)/vfware ../../demo/$(OEM_VENDOR)/ipcam
	#cp ../../demo/$(OEM_VENDOR)/vfware ../../../../../../../nfs/realtek/ipcam -f
endif
else
	echo finish
	#cp ../../demo/$(OEM_VENDOR)/debug/vfware ../../../../../nfs/vfware_debug -f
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

pack:
	./../make_img.sh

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
#
# include dependency files if they exist
#
PreBuild:
app: $(OBJS)
	$(AR) crus $@ $(OBJS)

#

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
	
jiuanys:$(OBJS_jiuanys)
	$(AR) crus $(LIBAPP_jiuanys) $^	

edmp:$(OBJS_edmp)
	$(AR) crus $(LIBAPP_edmp) $^	

tutk:$(OBJS_tutk)
	$(AR) crus $(LIBAPP_tutk) $^	

hsdp2p:$(OBJS_hsdp2p)
	$(AR) crus $(LIBAPP_hsdp2p) $^	

hdmp:$(OBJS_hdmp)
	$(AR) crus $(LIBAPP_hdmp) $^	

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
	rm -f $(LIBAPP_jiuanys)
	rm -f $(LIBAPP_edmp)
	rm -f $(LIBAPP_tutk)
	rm -f $(LIBAPP_hsdp2p)
	rm -f $(LIBAPP_hdmp)
                
                
