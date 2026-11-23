COMLIBSDIR_HISI=$(PLATFORMDIR)/NT_SDK

#LDLIBSO += -L$(COMLIBSDIR_HISI) \
#	-lhdal \
#	-lvendor_isp \
#	-lprebuilt_isp \
#	-lprebuilt_cv \
#	-lvendor_cv -lvos \
#	-lvendor_media -lvendor_ai3 \
#	-lvendor_ai3_pub \
#	-lprebuilt_limit_fdet \
#	-lprebuilt_pvdcnn \
#	-lprebuilt_modules_lib \
#	-lprebuilt_ai


COMLIBS_HISI=\
	$(COMLIBSDIR_HISI)/libhdal.a\
	$(COMLIBSDIR_HISI)/libvendor_isp.a\
	$(COMLIBSDIR_HISI)/libprebuilt_isp.a\
	$(COMLIBSDIR_HISI)/libprebuilt_cv.a\
	$(COMLIBSDIR_HISI)/libvendor_cv.a\
	$(COMLIBSDIR_HISI)/libvos.a\
	$(COMLIBSDIR_HISI)/libvendor_media.a\
	$(COMLIBSDIR_HISI)/libvendor_ai3.a\
	$(COMLIBSDIR_HISI)/libvendor_ai3_pub.a\
	$(COMLIBSDIR_HISI)/libprebuilt_limit_fdet.a\
	$(COMLIBSDIR_HISI)/libprebuilt_pvdcnn.a\
	$(COMLIBSDIR_HISI)/libprebuilt_fdcnn.a\
	$(COMLIBSDIR_HISI)/libprebuilt_modules_lib.a\
	$(COMLIBSDIR_HISI)/libprebuilt_ai.a
	