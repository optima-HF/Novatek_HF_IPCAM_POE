
#
#CFLAGS += -DLMT_TITLE_LEN
#CFLAGS += -DFUNC_MUTILINE_TITLE
CFLAGS += -D_REENTRANT -DLINUX -DUCLINUX -DDVR_HI
ifeq ($(debug),1)
	CFLAGS += -Wall -g $(INC_PATH)
endif

ifneq ($(TUYAP2P),ON)
CFLAGS	+=  -D_NET_USE_DHCPCLIENT -D_HAVE_WEB_FLASH_REGION
endif
CFLAGS	+=	-DUSING_PROTOCOL_NTP -DUSING_PROTOCOL_NTP_OP
CFLAGS	+=	-DUSING_DDNS
#CFLAGS	+=	-DFUNCTION_NET_ALARM_CENTER
CFLAGS 	+= -DFUNC_GET_HWSN
#CFLAGS 	+= -DFUNC_WDT
CFLAGS += -DFUNCTION_SUPPORT_98_UPGRADE

#
CFLAGS 	+= -DLOG_APPEND_NETABORT

#,web
ifeq ($(NEWWEB),ON)
ifeq ($(JIUANYSCLOUD),ON)
FUN_DDNS_NEW=OFF
else ifeq ($(EDMPCLOUD), ON)
FUN_DDNS_NEW=OFF
else


CFLAGS	+=	-D_USE_SMTP_MODULE
endif
endif

####//#tiger
CFLAGS	+=	-D_FUN_RECORD_MULTISTREAM
#tiger//start//20130607for RESET
CFLAGS	+=	-DSDK_3516
#tiger//stop//20130607for RESET
#osd 
CFLAGS += -D_SUPPORT_OSD_ZOOM_

#CFLAGS	+=	-DRECORD_NET_THREAD_MULTI
#CFLAGS	+=	-DSNAP_NET_THREAD_MULTI
#upnp
CFLAGS += -D_FUNC_UPNP_MOUDLE

#2761
#CFLAGS += -D_2761_EXCEPTION_CHK_

ifeq ($(USB_JIMI_4G_MODULE), ON)
CFLAGS += -D_USB_JIMI_4G_MODULE 
endif

ifeq ($(JIUANYSCLOUD),ON)
testval=""
else ifeq ($(EDMPCLOUD), ON)
testval=""
else ifeq ($(TUTK), ON)
testval=""
else
CFLAGS += -D_FUN_DDNS_NEW  -D_FUN_DDNS_NEW_QingDaoMeiBu
endif

#rtspedmpedmpsdkrtsp
CFLAGS += -DFUNCTION_SUPPORT_RTSP
CFLAGS += -DFUNCTION_SUPPORT_RTSP_MULTICAST
SUPPORT_RTSP = 1

#ip
CFLAGS	+=	-D__NET_AUTO_SERCH_DEVICEIP

#
#CFLAGS	+=	-DNET_AUTO_REGISTER

#dns
#CFLAGS	+= -D_DNS_FUNCTION=1

#,webftp
ifeq ($(NEWWEB),ON)
#CP-FTP
ifeq ($(JIUANYSCLOUD),ON)
testval=""
else ifeq ($(EDMPCLOUD), ON)
testval=""
else ifeq ($(TUTK), ON)
testval=""
else
#ftp
#ftp
ifeq ($(FTP_ENABLED),ON)
CFLAGS += -DFTP_TRAN_SNAPSHOT=1
CFLAGS	+=	-DFUNC_FTP_UPLOAD
ifeq ($(EDMPCLOUD),ON)
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/edmp/curl
endif #EDMPCLOUD
endif #FTP_ENABLED
endif
endif #NEWWEB

#Email
CFLAGS += -DALM_REQUIRE_SNAP_EMAIL=1

#
CFLAGS += -DUSE_SUPER_PASSWORD=\"vision\"

#CFLAGS += -DFUN_TRANS_COMM
#CFLAGS += -DDBG_PROXY

#
#CFLAGS += -DDEF_RESOLUTION_ADJUST 

#TF,SYS_NO_RECORD,
#CFLAGS += -DDEF_CONSOLE_REDIRECT
#CFLAGS += -DSYS_NO_RECORD

#TF
ifeq ($(SD_RECORD),ON)
CFLAGS	+=	-D_FUN_SD_RECORD
endif

CFLAGS += -DVN_IPC
ifeq ($(NO_RECORD),ON)
	CFLAGS += -DSYS_NO_RECORD
endif
CFLAGS += -DSYS_NO_DISPLAY
CFLAGS += -DSYS_NO_GUI
CFLAGS += -DSYS_NO_BACKUP
CFLAGS += -DSYS_NO_PLAY
CFLAGS += -DSYS_NO_FRONTBOARD_FUNCTION
CFLAGS += -DFUNC_FRONTBOARD_CTRL
CFLAGS += -DSYS_NO_MOUSE
CFLAGS += -DENC_SUPPORT_SNAPSHOT

include $(SRCROOT)/Build/SrcFileList

#
SRCS_gbl += $(SRCS_InterVideo)


#NEW rtsp
ifeq ($(RTSPNEW_PROTOCL),RTSPNEW)
	include ../src_intervideo_rtsp
	SRCS_gbl += $(SRCS_RTSPNEW)
	CFLAGS += -D__INTERVIDEO_
	CFLAGS  += -DRTSPNEW
endif

ifeq ($(RTSP_NO_HTTP),ON)
	CFLAGS += -DRTSP_NO_HTTP
endif

#NEW WEB
ifeq ($(NEWWEB),ON)
	include ../src_intervideo_webserver
	SRCS_gbl += $(SRCS_WEBSERVER)
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DUSE_INTERNAL_HTTPD
	CFLAGS += -D_NET_USE_DHCPCLIENT -D_HAVE_WEB_FLASH_REGION
endif


ifeq ($(GB28181),ON)
	include ../src_intervideo_gb28181
	SRCS_gbl += $(SRCS_GB28181)
	CFLAGS	 +=	-I$(SRCROOT)/Include/Intervideo/GB28181 -I$(SRCROOT)/Intervideo/Rtsp
	CFLAGS   += -D__INTERVIDEO_
	CFLAGS   += -DGB28181
endif

ifeq ($(DaHua),ON)
	include ../src_intervideo_dahua
	SRCS_gbl += $(SRCS_DAHUA)
	CFLAGS	 +=	-I$(SRCROOT)/Include/Intervideo/DaHua
	CFLAGS   += -DDAHUA_PRIVATE
endif

ifeq ($(HK),ON)
	include ../src_intervideo_hk
	SRCS_gbl += $(SRCS_HK)
	CFLAGS	 +=	-I$(SRCROOT)/Include/Intervideo/hk
	CFLAGS   += -DHK_PARIVATE
endif

ifeq ($(ISP), ON)
	CFLAGS += -DFUN_SUPPORT_COLOR_TYPE
	CFLAGS += -DFUN_SUPPORT_ISP
endif

ifeq ($(SETOSD_BITMAP), ON)
	CFLAGS += -DOSDSETBITMAP
endif

ifeq ($(MATRIXOSD), ON)
	CFLAGS += -DMATRIXOSD
endif

ifeq ($(COMTRANSPIC), ON)
	CFLAGS += -DCOM_TRANS_PIC
endif

ifeq ($(CUSTOMSNAP), ON)
	CFLAGS += -DENC_SUPPORT_CUSTOMTOMSNAP
endif

ifeq ($(FACECAPTURE), ON)
	CFLAGS += -DFACE_CAPTURE
endif

ifeq ($(HTTP_SNAP), ON)
	CFLAGS += -D_SUPPORT_HTTP_SNAP
endif

ifeq ($(SUPPLYLIGHT), ON)
	CFLAGS += -DFUN_SUPPORT_SUPPLY_LIGHT
endif

ifeq ($(INTERCOM_SERVER), ON)
	CFLAGS += -D_INTERCOM_SERVER
endif

#
ifneq ($(findstring $(CLIENT_TYPE),05 10 11 88 12 89),)
	CFLAGS += -DCLIENT_TYPE$(CLIENT_TYPE)
endif
#
ifneq ($(findstring $(CLIENT_TYPE),C093),)
	CFLAGS += -DCLIENT_TYPE_$(CLIENT_TYPE)
endif
ifeq ($(CLIENT_TYPE),10)
	CFLAGS += -DSUPPORT_HD_SUB
endif

#CFLAGS += -DRPODUCT_VERSION_$(RPODUCT_VERSION)

ifeq ($(COOLVIEW), ON)
	CFLAGS += -DSUPPORT_COOLVIEW
endif

ifeq ($(ONVIFNEW),ON)
	include ../src_intervideo_onvif
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Onvif
	CFLAGS += -DEPOLL
	#CFLAGS += -DHTTPS
	CFLAGS += -DHTTPD
	CFLAGS += -DDEVICEIO_SUPPORT
	#CFLAGS += -DPROFILE_G_SUPPORT
	#CFLAGS += -DPROFILE_C_SUPPORT
	#CFLAGS += -DCREDENTIAL_SUPPORT
	#CFLAGS += -DACCESS_RULES
	#CFLAGS += -DSCHEDULE_SUPPORT
	CFLAGS += -DAUDIO_SUPPORT
	CFLAGS += -DMEDIA2_SUPPORT
	CFLAGS += -DPTZ_SUPPORT
	CFLAGS += -DVIDEO_ANALYTICS
	#CFLAGS += -DTHERMAL_SUPPORT
	#CFLAGS += -DRECEIVER_SUPPORT
	CFLAGS += -DIPFILTER_SUPPORT
	#CFLAGS += -DPROFILE_Q_SUPPORT
	#CFLAGS += -DLIBICAL
	CFLAGS += -DONVIFNEW
ifeq ($(NEWWEB),ON)
	CFLAGS += -DONVIFAPPWEB
endif
ifeq ($(ONVIFDEVPWD),ON)
	CFLAGS += -DONVIF_DEV_PWD
endif
endif

ifeq ($(HSDP2P),ON)
	include ../src_intervideo_hsdp2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Hsdp2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DHSDP2P
endif


ifeq ($(TUYAP2P),ON)
	include ../src_intervideo_tuyap2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Tuyap2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DTUYAP2P
endif
ifeq ($(TUYAWIRED),ON)
	CFLAGS += -DTUYAWIRED
endif
ifeq ($(TUYAWIFI),ON)
	CFLAGS += -DTUYAWIFI
endif
ifeq ($(TUYALTE),ON)
	CFLAGS += -DTUYALTE
endif
ifeq ($(QIPCP2P),ON)
	include ../src_intervideo_qipcp2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Qipcp2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DQIPCP2P
endif

ifeq ($(CLOSELIP2P),ON)
	include ../src_intervideo_closelip2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Closelip2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DCLOSELIP2P
endif

ifeq ($(PPCSP2P),ON)
	include ../src_intervideo_ppcsp2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Ppcsp2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DPPCSP2P
endif

ifeq ($(NEWWAYP2P),ON)
	include ../src_intervideo_newwayp2p
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/Newwayp2p
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DNEWWAYP2P
endif

ifeq ($(SHARPI),ON)
	include ../src_intervideo_sharpi
	CFLAGS += -DSHARPI
ifeq ($(LiftQRCodeScan),ON)
	CFLAGS += -DLiftQRCodeScan
endif
endif

ifeq ($(TIANYING),ON)
	include ../src_intervideo_tiany
	CFLAGS += -DTIANYING
endif

ifeq ($(GB_YUNHE),ON)
	CFLAGS += -DGB_YUNHE
endif

ifeq ($(HSDP2PCLOUDSTORAGE),ON)
	CFLAGS += -DHSDP2P_CLOUD_STORAGE
endif

ifeq ($(HSDP2PCLOUDOTA),ON)
	CFLAGS += -DHSDP2P_CLOUD_OTA
endif

#PTZ
#ifeq ($(SUPPORTPTZ),ON)
	CFLAGS += -DSUPPORTPTZ
#endif


ifeq ($(LIVECAM),ON)
	include ../src_intervideo_zdk
	CFLAGS += -I$(SRCROOT)/Net/RtspApp
	CFLAGS += -I$(SRCROOT)/Include/Devices
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/LiveCam
	CFLAGS += -DLIVEVIEW
	CFLAGS += -DZDK_YUN_FUNC
ifeq ($(ZDK_VERSION),RELEASE)
	CFLAGS += -DRELEASEVERSION
else
	CFLAGS += -DWJAVERSION
endif
endif

#Zbar wifi
ifeq ($(ZBARQRCODE_WIFI),ON)
	CFLAGS += -DZBAR_QR_CODE_WIFI
endif
#BLUETOOTHwifi
ifeq ($(BLUETOOTH_WIFI),ON)
	CFLAGS += -DBLUETOOTH_CONFIG_WIFI
endif
#RTL8723CUTwifi
ifeq ($(RTS_BLE_WIFI),ON)
	CFLAGS += -DRTSBLE_CONFIG_WIFI
endif

#4G
ifeq ($(NETWORK_MOBILE_4G),ON)
	CFLAGS += -DCONNECT_NETWORK_MOBILE
endif

#
ifeq ($(NETWORK_WIRED),ON)
	CFLAGS += -DCONNECT_NETWORK_WIRED
endif

#WiFi
ifeq ($(WIFI_QUICKCONNECT),ON)
	CFLAGS += -DWIFI_QUICKCONNECT
endif

ifeq ($(SIGNALINKS_WIFI),ON)
	CFLAGS += -DSIGNALINKS_WIFI
endif

#
ifeq ($(AIC_WIFI_MODULE),ON)
	CFLAGS += -DAIC_WIFI_MODULE
endif

ifeq ($(AIC_LBH_MODULE),ON)
	CFLAGS += -DAIC_LBH_MODULE
endif

#
ifeq ($(XM_PRIVATE),ON)
	CFLAGS += -DXM_PRIVATE
endif

#
ifeq ($(CLOUD_PLATFORM),ON)
	CFLAGS += -DCLOUD_PLATFORM
endif

#
ifeq ($(LAMPSOURCEMODE),ON)
	CFLAGS += -DLAMP_SOURCE_MODE
endif

#
ifeq ($(DOUBLELIGHTSOURCE),ON)
	CFLAGS += -DDOUBLE_LIGHT_SOURCE
endif

ifeq ($(JIUANYSCLOUD),ON)
	include ../src_intervideo_jiuanys
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/jiuanys
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DJIUANYS
endif

ifeq ($(EDMPCLOUD),ON)
	include ../src_intervideo_edmp
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/edmp
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/edmp/mbedtls
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DEDMPCLOUD
ifeq ($(EDMPSDK_WITH_ONVIF),ON)
	CFLAGS += -DEDMPSDK_WITH_ONVIF
endif
endif

ifeq ($(TUTK),ON)
	include ../src_intervideo_tutk
	CFLAGS += -I$(SRCROOT)/Include/Mbedtls
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/tutk
	CFLAGS += -I$(SRCROOT)/Intervideo/tutk
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DTUTK
endif

ifeq ($(HIFOCUS),ON)
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DHIFOCUS
endif
# hfocus edmpsdk
ifeq ($(HDMPCLOUD),ON)
	include ../src_intervideo_hdmp
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/hdmp
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/hdmp/mbedtls
	CFLAGS += -D__INTERVIDEO_
	CFLAGS += -DHDMPCLOUD
endif


ifeq ($(MQTT_CLIENT), ON)
	CFLAGS += -I$(SRCROOT)/Include/Net/MQTTClient
	CFLAGS += -DMQTT_CLIENT
endif

ifeq ($(SHARPI_HTTP_OTA), ON)
	CFLAGS += -DSHARPI_HTTP_OTA
endif

ifeq ($(BAOLAN_HTTP_OTA), ON)
	CFLAGS += -DBAOLAN_HTTP_OTA
endif

ifeq ($(RTMP_CLIENT), ON)
	CFLAGS += -I$(SRCROOT)/Net/RtmpClient
	CFLAGS += -DRTMP_CLIENT
endif

#web,web
ifeq ($(NEWWEB),ON) 
	include ../src_intervideo_websocket
	ifeq ($(EDMPCLOUD),ON)
		CFLAGS += -I$(SRCROOT)/Intervideo/websocket/
		CFLAGS += -I$(SRCROOT)/Include/Intervideo/edmp/libwebsockets_edmp
		CFLAGS += -I$(SRCROOT)/Include/Intervideo/edmp/libwebsockets_edmp/tls
	else ifeq ($(HDMPCLOUD),ON)
		CFLAGS += -I$(SRCROOT)/Intervideo/websocket/
		CFLAGS += -I$(SRCROOT)/Include/Intervideo/hdmp/libwebsockets_edmp
		CFLAGS += -I$(SRCROOT)/Include/Intervideo/hdmp/libwebsockets_edmp/tls	
	else
		CFLAGS += -I$(SRCROOT)/Include/Websocket
		CFLAGS += -I$(SRCROOT)/Intervideo/websocket/
		CFLAGS += -I$(SRCROOT)/Include/openssl
	endif
	CFLAGS += -DWEBSOCKET_SERVER
endif

ifeq ($(ONLY_WIFI_ONVIF),ON)
	CFLAGS += -DONLY_WIFI_ONVIF
endif

ifeq ($(ACCUMSMART),ON)
	CFLAGS += -DACCUMSMART
	CFLAGS += -I$(SRCROOT)/Include/accumsmart/
endif


#wifi 
ifeq  ($(BRIDGELINK),ON)
	CFLAGS	+=	-DBRIDGELINK
endif


ifeq  ($(RTSPSSL_ENABLED),ON)
	CFLAGS	+= -DRTSPSSL
endif

ifeq  ($(RTMP_ENABLE),ON)
	CFLAGS	+= -DLIBACC
	CFLAGS	+= -DLIBRTMP
ifeq  ($(RTMPS_ENABLE),ON)
	CFLAGS	+= -DLIBRTMPS
endif
endif

ifeq  ($(USEOPENSSL),ON)
	CFLAGS	+=-DENABLETLS -DUSEOPENSSL
endif

ifeq  ($(USEMBDETLS),ON)
	CFLAGS	+=-DENABLETLS -DUSEMBDETLS
	CFLAGS += -I$(SRCROOT)/Include/Intervideo/hdmp
endif

ifeq ($(STQC_CRYPTO),ON)
	CFLAGS	+=-DSTQC_CRYPTO
endif

ifeq  ($(AUTOFOUCS_ENABLE),ON)
	CFLAGS	+=-DAUTOFOUCS_ENABLE
endif

ifeq  ($(LIBCURL),ON)
	CFLAGS	+=-DLIBCURL
endif

CFLAGS += -I$(SRCROOT)/Include/safeclib/

# snmp
ifeq ($(SNMP_ENABLED), ON)
	CFLAGS += -DSUPPORT_SNMP
	CFLAGS += -I$(SRCROOT)/Net/snmp
	CFLAGS += -I$(SRCROOT)/Net/snmp/handlers
endif

ifeq ($(SSH_ENABLED), ON)
	CFLAGS += -DSUPPORT_SSH
endif
