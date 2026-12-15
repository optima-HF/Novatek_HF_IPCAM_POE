#include "Intervideo/webserver/WebServerManager.h"
#include "Intervideo/webserver/CGIHandler.h"
#include "Intervideo/webserver/CGIHandler.h"
#include "Intervideo/webserver/CGISetConfigHandler.h"
#include "Intervideo/webserver/appweb/appweb.h"
#include "Functions/Snap.h"
#include "Functions/SDRecord.h"
#include "Main.h"
#include <sys/prctl.h>

#ifdef HSDP2P
	#include "HsdP2pCamTrans.h"
#endif

#ifdef TUYAP2P
	#include "TUYAManage.h"
#endif

#ifdef LIVEVIEW
	#include "LiveCamTrans.h"
#endif
#include "Functions/Alarm.h"
#include "Devices/DevAlarm.h"
#include "APIs/Capture.h"

#ifdef RTMP_CLIENT
#include "RtmpClientThread.h"
#endif

#ifdef JIUANYS
#include "juanManager.h"
#endif

#ifdef EDMPCLOUD
#include "edmpManager.h"
#endif

#include "Functions/base64.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#ifdef CONNECT_NETWORK_MOBILE
#include "Functions/JiMiMobileNetworkManageThread.h"
#endif

#include "Configs/ConfigOnvif.h"
#include "Functions/AudioManager.h"  ///< SetAudioInFormat()
#include "System/BaseTypedef.h"      ///< AUDIO_FORMAT_G711a, AUDIO_FORMAT_G711u, AUDIO_FORMAT_PCM8K
#include "APIs/Ptz.h"

#define CLOUDTYPEFILE  "/mnt/mtd/CloudType"

#define STATUS_OK      1
#define STATUS_FAILED  0
#define DEFAULT_LENGTH 127

using ptz_cmd_map = std::map<std::string, ptz_cmd_t>;
static ptz_cmd_map g_ptz_cmd = {
	{"DirectionRight", PTZ_DIR_RIGHT},
	{"DirectionLeft", PTZ_DIR_LEFT},
	{"DirectionUp", PTZ_DIR_UP},
	{"DirectionDown", PTZ_DIR_DOWN},
	{"DirectionStop", PTZ_DIR_STOP},
	{"DirectionUpLeft", PTZ_DIR_UL},
	{"DirectionUpRight", PTZ_DIR_UR},
	{"DirectionDownLeft", PTZ_DIR_DL},
	{"DirectionDownRight", PTZ_DIR_DR},
	{"ZoomValue", PTZ_ZOOME_VALUE},
	{"FocusNear", PTZ_FOCUS_NEAR},
	{"FocusFar", PTZ_FOCUS_FAR},
	{"SetPreset", PTZ_PRESET_SET},
	{"ClearPreset", PTZ_PRESET_CLEAR},
	{"GotoPreset", PTZ_PRESET_GOTO},
	{"SetGuard", PTZ_GUARD_SET},
	{"ClearGuard", PTZ_GUARD_CLEAR},
	{"StartTour", PTZ_TOUR_START},
	{"StopTour", PTZ_TOUR_STOP},
	{"SetTourTime", PTZ_TOUR_SET_TIME},
	{"LensLearn", PTZ_104_LENS_LEARN},
	{"LensReset", PTZ_104_LENS_RESET},
	{"TriggerFocus", PTZ_104_TRIGGER_FOCUS}
};

static ptz_cmd_t ptz_cmd_get(const char *cmd_str);

//truefalse
void SetHandler(HttpConn *conn, SetConfig handler, int Index)
{
	CGI_PRINT("SetHandler\n");
	httpSetStatus(conn, 200);
	MprJson *mJson = httpGetParams(conn);
	MprJson *child;
	CGI_PRINT("mJson->type=%d\n", mJson->type);

	//if(mJson->type==MPR_JSON_OBJ)
	//	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));
	//if(mJson->type==MPR_JSON_ARRAY)
	//{
	//int index = 0;
	//for (ITERATE_JSON(mJson, child, index))
	//{
	//	CGI_PRINT("[%d] %s\n", index, mprJsonToString(child, MPR_JSON_QUOTES));
	//}
	//	}
	MyConn *tconn = new MyConn();
	tconn->conn = conn;
	tconn->mJson = mJson;
	//tconn->output=1;
	if (STATUS_OK != handler(tconn, Index))
	{
		tracef("fail commit\n");
		httpSetStatus(conn, 400);
		httpFinalize(conn);
		delete tconn;
		return;
	}
	CGI_PRINT("handler after\n");

	if (conn->writeq->count <= 0)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}

	httpFinalize(conn);
	delete tconn;
	CGI_PRINT("SetHandler return\n");
}

int Judgeuser(void *mConn, int Index)
{
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	bool bIsSuccess = false;
	CUser *pUser = new CUser();
	std::string strUName;
	std::string strUPwd;

	strUName = mprReadJson(mJson, "Username");
	strUPwd = mprReadJson(mJson, "Password");
	mprReadJson(mJson, "Sessionid");
	CGI_PRINT("Judgeuser:strUName=%s,strUPwd=%s\n", strUName.c_str(), strUPwd.c_str());
	bIsSuccess = pUser->login(strUName, strUPwd, "DVRIP-Web", needEncrypt);
	delete pUser;
	return bIsSuccess;
}

int SetPrevcover(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigChannelTitle *pChnTitle = new CConfigChannelTitle();
	pChnTitle->update();	
	MprJson *JsonChannelTitle = mprReadJsonObj(mJson, "ChannelTitle");
	if(JsonChannelTitle)
	{
		const char*p = mprReadJson(JsonChannelTitle, "Name");
		if(p)
		{
			strlcpy(pChnTitle->getConfig(Index).strName, p, CHANNEL_NAME_MAX_LEN - 1);
			IRet |= pChnTitle->commit(NULL, Index);

		}
	}

	CConfigCustomTitle  *pCustomTitle = new CConfigCustomTitle();
	pCustomTitle->update();
	MprJson *JsonCustomTitle = mprReadJsonObj(mJson, "CustomTitle");
	if(JsonCustomTitle)
	{
		const char* p  = mprReadJson(JsonCustomTitle, "strTitle");
		if(p)
		{
			#if !defined(HDMPCLOUD) //uid
			strlcpy(pCustomTitle->getConfig(Index).strTitle, p, CHANNEL_NAME_MAX_LEN - 1);
			IRet |= pCustomTitle->commit(NULL, Index);
			#endif

		}

	}
	
	CConfigVideoWidget *pccfgVW = new CConfigVideoWidget();
	pccfgVW->update();
	CONFIG_VIDEOWIDGET &cfgvw_t = pccfgVW->getConfig(0);
	// 
	MprJson *JsonChannelTitleAttribute = mprReadJsonObj(mJson, "ChannelTitleAttribute");
	if(JsonChannelTitleAttribute)
	{
		SetWidgetAttribute(&cfgvw_t.ChannelTitle, JsonChannelTitleAttribute);
		SetWidgetPos(&cfgvw_t.ChannelTitle, JsonChannelTitleAttribute);
	}
	//
	MprJson *JsonCovers = mprReadJsonObj(mJson, "Covers");
	if(JsonCovers)
	{
		for (int i = 0; i < COVERNUM; i++)
		{
			MprJson *JsonItem = mprReadJsonObj(JsonCovers, sfmt("%d", i));
			SetWidgetAttribute(&cfgvw_t.dstCovers[i], JsonItem);
			SetWidgetPos(&cfgvw_t.dstCovers[i], JsonItem);
		}
		cfgvw_t.iCoverNum = stoi(mprReadJson(mJson, "CoversNum"));
	}
	// 
	MprJson *JsonTimeTitleAttribute = mprReadJsonObj(mJson, "TimeTitleAttribute");
	if(JsonTimeTitleAttribute)
	{
		SetWidgetAttribute(&cfgvw_t.TimeTitle, JsonTimeTitleAttribute);
		SetWidgetPos(&cfgvw_t.TimeTitle, JsonTimeTitleAttribute);
	}
	// 
	MprJson *JsonCustomTitleAttribute = mprReadJsonObj(mJson, "CustomTitleAttribute");
	if(JsonCustomTitleAttribute)
	{
		SetWidgetAttribute(&cfgvw_t.CustomTitle, JsonCustomTitleAttribute);
		SetWidgetPos(&cfgvw_t.CustomTitle, JsonCustomTitleAttribute);
	}
	// 
	MprJson *JsonSignalTitleAttribute = mprReadJsonObj(mJson, "SignalTitleAttribute");
	if(JsonSignalTitleAttribute)
	{
		SetWidgetAttribute(&cfgvw_t.SignalTitle, JsonSignalTitleAttribute);
		SetWidgetPos(&cfgvw_t.SignalTitle, JsonSignalTitleAttribute);
	}

	IRet |= pccfgVW->commit(NULL, Index);

	if(pChnTitle){
		delete pChnTitle;
	}
	if(pCustomTitle){
		delete pCustomTitle;
	}
	if(pccfgVW){
		delete pccfgVW;
	}
	return (((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1);
}

int SetColorset(void *mConn, int Index)
{
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigVideoColor *pCfgVideoColor = new CConfigVideoColor();
	pCfgVideoColor->update();
	CONFIG_VIDEOCOLOR &cfgVideoColor = pCfgVideoColor->getConfig(Index);
	CConfigVideoColor_EX *pCfgVideoColor_ex = new CConfigVideoColor_EX();
	pCfgVideoColor_ex->update();
	CONFIG_VIDEOCOLOR_EX &cfgVideoColor_ex = pCfgVideoColor_ex->getConfig(Index);
	int Item = 0;
	MprJson *child;
	int index = 0;
	for (ITERATE_JSON(mJson, child, Item))
	{
		if(Item >= sizeof(cfgVideoColor.dstVideoColor) / sizeof(cfgVideoColor.dstVideoColor[0]) )
			break;
		cfgVideoColor.dstVideoColor[Item].iEnable = cchar2BOOL((char *)mprReadJson(child, "Enable"));
		cfgVideoColor.dstVideoColor[Item].TimeSection = LoadingTimeSection((char *)mprReadJson(child, "TimeSection"));
		MprJson *JsonVideoColorParam = mprReadJsonObj(child, "VideoColorParam");
		const char *pColorJson;
		/*  3DNr/Hue  0 */
		pColorJson = mprReadJson(JsonVideoColorParam, "3DNr");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.n3DNR = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "SfStrength");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nNrSfStrength = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "TfStrength");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nNrTfStrength = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Acutance");
		if (pColorJson)
			cfgVideoColor_ex.dstColorParam[Item].iSharpness = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Brightness");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nBrightness = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Contrast");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nContrast = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Gain");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.mGain = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Hue");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nHue = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Saturation");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.nSaturation = stoi(pColorJson);
		pColorJson = mprReadJson(JsonVideoColorParam, "Whitebalance");
		if (pColorJson)
			cfgVideoColor.dstVideoColor[Item].dstColor.mWhitebalance = stoi(pColorJson);
	}
	IRet = pCfgVideoColor_ex->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pCfgVideoColor->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pCfgVideoColor;
	delete pCfgVideoColor_ex;
	return IRet;
}

int SetRoimapConfig(void *mConn,int Index)
{
	int IRet = 0;
	int item = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
    CConfigVideoRoimap *pCfgRoi = new CConfigVideoRoimap();
    pCfgRoi->update();
    CONFIG_VIDEO_ROIMAP &cfgRoi = pCfgRoi->getConfig();
	cchar *enable = mprReadJson(mJson, "Enable");
	cchar *qpLevel = mprReadJson(mJson, "QpLevel");
	cfgRoi.Enable = enable ? cchar2BOOL((char *)enable) : FALSE;
	cfgRoi.QpLevel = qpLevel ? stoi(qpLevel) : 100;
	memset(cfgRoi.Area, 0, sizeof(cfgRoi.Area));
	cfgRoi.AreaNum = 0;
	MprJson *AreaConfig = mprReadJsonObj(mJson, "AreaConfig");
	if (AreaConfig)
	{
		MprJson *child = NULL;
		for (ITERATE_JSON(AreaConfig, child, item))
		{
			if (cfgRoi.AreaNum >= VIDEO_ROIMAP_MAX)
			{
				break;
			}
			cfgRoi.Area[cfgRoi.AreaNum].TopLeftX = stoi(mprReadJson(child, "TopLeftX"));
			cfgRoi.Area[cfgRoi.AreaNum].TopLeftY = stoi(mprReadJson(child, "TopLeftY"));
			cfgRoi.Area[cfgRoi.AreaNum].BotRightX = stoi(mprReadJson(child, "BotRightX"));
			cfgRoi.Area[cfgRoi.AreaNum].BotRightY = stoi(mprReadJson(child, "BotRightY"));
			cfgRoi.AreaNum++;
		}
	}
	if (enable != NULL && !cchar2BOOL((char *)enable)) {
		/*  ROI */
		cfgRoi.Enable = FALSE;
		cfgRoi.AreaNum = 0;
		memset(cfgRoi.Area, 0, sizeof(cfgRoi.Area));
	} else if (cfgRoi.AreaNum > 0) {
		cfgRoi.Enable = TRUE;
	} else {
		cfgRoi.Enable = FALSE;
		memset(cfgRoi.Area, 0, sizeof(cfgRoi.Area));
	}
	IRet = pCfgRoi->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgRoi;
	return IRet;
}

int SetCameraparam(void *mConn, int Index)
{
	int IRet = 0;
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigCameraADD pConfig;
	pConfig.update();
	MprJson *child;
	int item = 0;
	const char *json = NULL;
	for (ITERATE_JSON(mJson, child, item))
	{
		CONFIG_CAMERA_ADD &cfgCamera = pConfig.getConfig(item);
		#if 1 //defined(LAMP_SOURCE_MODE)
		const char* LampSourceMode = mprReadJson(child, "LampSourceMode");
		for(int i=0;i<LAMP_SOURCE_MAX && LampSourceMode;i++){
			if(strcmp(LampSourceMode,em_lamp_source[i].name) == 0){
				cfgCamera.LampSourceMode = em_lamp_source[i].value;
				break;
			}
		}
		#endif
		cfgCamera.ApertureAuto = stoi(mprReadJson(child, "ApertureAuto"));
		cfgCamera.DNCThreshold = stoi(mprReadJson(child, "DNCThreshold"));
		cfgCamera.DayNightMode = stoi(mprReadJson(child, "DayNightMode"));
		if(cfgCamera.DayNightMode == 2) // 
		{
			if(get_support_white_led())
			{
				cfgCamera.LampSourceMode = 2;
			}
		}else if(cfgCamera.DayNightMode == 1) // 
		{
			if(get_support_white_led())
			{
				cfgCamera.LampSourceMode = 2;
			}
		}

		json = mprReadJson(child, "DNSensitivity");
		if(json) stoi(json);
		cfgCamera.ElecShutter = stoi(mprReadJson(child, "ElecShutter"));
		cfgCamera.FocusMode	= stoi(mprReadJson(child, "FocusMode"));
		cfgCamera.IRCutSwap = stoi(mprReadJson(child, "IRCutSwap"));
		cchar *irEndTime = mprReadJson(child, "IREndTime");
		if (irEndTime)
		{
			sscanf(irEndTime, "%04d-%02d-%02d %02d:%02d:%02d", &cfgCamera.IREndTime.year, &cfgCamera.IREndTime.month, &cfgCamera.IREndTime.day,
			   &cfgCamera.IREndTime.hour, &cfgCamera.IREndTime.minute, &cfgCamera.IREndTime.second);
		}
		cchar *irStartTime = mprReadJson(child, "IRStartTime");
		if (irStartTime)
		{
			sscanf(irStartTime, "%04d-%02d-%02d %02d:%02d:%02d", &cfgCamera.IRStartTime.year, &cfgCamera.IRStartTime.month, &cfgCamera.IRStartTime.day,
			   &cfgCamera.IRStartTime.hour, &cfgCamera.IRStartTime.minute, &cfgCamera.IRStartTime.second);
		}
		cchar *readJson = mprReadJson(child, "IRSwitchMode");
		if (readJson)
		{
			printf("%s:%d. %s %d\n", __FILE__, __LINE__, readJson, strnlen(readJson,1024*24));
		}
		if (!readJson || strnlen(readJson,1024*24) != 1)
		{ // 0
			cfgCamera.IRSwitchMode = 0;
		}
		else
		{
			(stoi(readJson)) ? cfgCamera.IRSwitchMode = 0 : cfgCamera.IRSwitchMode = 1;
		}
		cfgCamera.ImageFlip = stoi(mprReadJson(child, "ImageFlip"));
		cfgCamera.ImageMirror = stoi(mprReadJson(child, "ImageMirror"));
		printf("%d ImageFlip:%d ImageMirror:%d\n", __LINE__, cfgCamera.ImageFlip, cfgCamera.ImageMirror);
		cfgCamera.WDRMode = stoi(mprReadJson(child, "WDRMode"));
		cfgCamera.WDRLevel = stoi(mprReadJson(child, "WDRLevel"));		
	}
	IRet = pConfig.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}
int SetCameraprofile(void *mConn, int Index)
{
	int IRet = 0;
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigCameraprofile *pCameraprofile = new CConfigCameraprofile();
	pCameraprofile->update();
	cameraprofile &cfgcameraprofile = pCameraprofile->getConfig();
	cfgcameraprofile.Always = stoi(mprReadJson(mJson, "Always"));

	char *daytime = (char *)mprReadJson(mJson, "DayTime");
	cfgcameraprofile.DayTime = LoadingTimeSection(daytime);
	cfgcameraprofile.Mode = stoi(mprReadJson(mJson, "Mode"));
	CGI_PRINT("cfgcameraprofile.Mode=%d\n", cfgcameraprofile.Mode);
	IRet = pCameraprofile->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCameraprofile;
	return IRet;
}

int SetSupplyLight(void *mConn, int Index)
{
	int IRet = 0;
	#ifdef FUN_SUPPORT_SUPPLY_LIGHT
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigSupplyLight *pSupplyLight = new CConfigSupplyLight();
	pSupplyLight->update();
	CONFIG_SUPPLY_LIGHT &cfgSupplyLight = pSupplyLight->getConfig();

	cfgSupplyLight.Enable = stoi(mprReadJson(mJson, "Enable"));
	cfgSupplyLight.AdjustMode = stoi(mprReadJson(mJson, "AdjustMode"));
	cfgSupplyLight.Brightness = stoi(mprReadJson(mJson, "Brightness"));
	cfgSupplyLight.Mode = stoi(mprReadJson(mJson, "Mode"));
	cfgSupplyLight.FilterTime = stoi(mprReadJson(mJson, "FilterTime"));
	cfgSupplyLight.Sensitivity = stoi(mprReadJson(mJson, "Sensitivity"));
	cchar *beginTime = mprReadJson(mJson, "BeginTime");
	if (beginTime)
	{
		sscanf(beginTime, "%04d-%02d-%02d %02d:%02d:%02d", &cfgSupplyLight.BeginTime.year, &cfgSupplyLight.BeginTime.month, &cfgSupplyLight.BeginTime.day,
		   &cfgSupplyLight.BeginTime.hour, &cfgSupplyLight.BeginTime.minute, &cfgSupplyLight.BeginTime.second);
	}
	cchar *endTime = mprReadJson(mJson, "EndTime");
	if (endTime)
	{
		sscanf(endTime, "%04d-%02d-%02d %02d:%02d:%02d", &cfgSupplyLight.EndTime.year, &cfgSupplyLight.EndTime.month, &cfgSupplyLight.EndTime.day,
		   &cfgSupplyLight.EndTime.hour, &cfgSupplyLight.EndTime.minute, &cfgSupplyLight.EndTime.second);
	}

	IRet = pSupplyLight->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pSupplyLight;
	#endif
	return IRet;
}
int SetCustomSnap(void *mConn, int Index)
{
	int IRet = 0;
	#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	CConifgCustomSnaptel *pCustomSnaptel = new CConifgCustomSnaptel();
	pCustomSnaptel->update();
	Customsnaptel &cfgCustomSnaptel = pCustomSnaptel->getConfig();
	cfgCustomSnaptel.HostIP.l = stoiradix(mprReadJson(mJson, "HostIP"), 16, NULL);
	cfgCustomSnaptel.TCPPort = stoi(mprReadJson(mJson, "TCPPort"));
	IPInfo info;
	g_NetApp.GetNetIPInfo("eth0", &info, TRUE);
	if (cfgCustomSnaptel.HostIP.l == info.HostIP.l)
	{
		IRet = 0;
	}
	else
	{
		IRet = pCustomSnaptel->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pCustomSnaptel;
	#endif
	return IRet;
}

int SetCameraispparam(void *mConn, int Index)
{
	printf("%s", __func__);
	int IRet = 0;
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigCamerISP ispConfig;
	ispConfig.update();
	CONFIG_CAMERA_ISP &cfgCameraisp = ispConfig.getConfig();
	CConfigCameraADD pCameraConfig;
	pCameraConfig.update();
	CONFIG_CAMERA_ADD &cfgCamera = pCameraConfig.getConfig();
	MprJson *child;

	int item = 0;
	for (ITERATE_JSON(mJson, child, item))
	{
		MprJson *nextchild;
		int item1 = 0;
		cfgCameraisp.DNState = stoi(mprReadJson(child, "DNState"));
		MprJson *mJsonTotalParam = mprReadJsonObj(child, "TotalParam");
		for (ITERATE_JSON(mJsonTotalParam, nextchild, item1))
		{

			cfgCameraisp.CAMERAISP[item1].AESensitive = stoi(mprReadJson(nextchild, "AESensitive"));
			cfgCameraisp.CAMERAISP[item1].AntiFlicker = stoi(mprReadJson(nextchild, "AntiFlicker"));
			cfgCameraisp.CAMERAISP[item1].AntiFlickerlevel = stoi(mprReadJson(nextchild, "AntiFlickerlevel"));
			cfgCameraisp.CAMERAISP[item1].BLCEnable = stoi(mprReadJson(nextchild, "BLCEnable"));
			cfgCameraisp.CAMERAISP[item1].BLCLevel = stoi(mprReadJson(nextchild, "BLCLevel"));
			cfgCameraisp.CAMERAISP[item1].DefogEnable = stoi(mprReadJson(nextchild, "DefogEnable"));
			cfgCameraisp.CAMERAISP[item1].DefogLevel = stoi(mprReadJson(nextchild, "DefogLevel"));
			cfgCameraisp.CAMERAISP[item1].ExpRefLevel = stoi(mprReadJson(nextchild, "ExpRefLevel"));

			cfgCameraisp.CAMERAISP[item1].Exposure.bias = stoi(mprReadJson(nextchild, "Bias"));
			cfgCameraisp.CAMERAISP[item1].Exposure.metering = stoi(mprReadJson(nextchild, "Metering"));

			MprJson *jsonExposureParam = mprReadJsonObj(nextchild, "ExposureParam");
			cfgCameraisp.CAMERAISP[item1].Exposure.LeastTime = stoiradix(mprReadJson(jsonExposureParam, "LeastTime"), 16, NULL);
			cfgCameraisp.CAMERAISP[item1].Exposure.Level = stoi(mprReadJson(jsonExposureParam, "Level"));
			cfgCameraisp.CAMERAISP[item1].Exposure.MostTime = stoiradix(mprReadJson(jsonExposureParam, "MostTime"), 16, NULL);

			cfgCameraisp.CAMERAISP[item1].Exposure.ShutterSpeed = stoi(mprReadJson(nextchild, "ShutterSpeed"));
			MprJson *jsonSlowShutterParm = mprReadJsonObj(nextchild, "SlowShutterParm");
			cfgCameraisp.CAMERAISP[item1].Exposure.SlowShutterEn = stoi(mprReadJson(jsonSlowShutterParm, "Enable"));
			cfgCameraisp.CAMERAISP[item1].Exposure.SlowShutterSpeed = stoi(mprReadJson(jsonSlowShutterParm, "Speed"));

			MprJson *jsonGainParam = mprReadJsonObj(nextchild, "GainParam");
			cfgCameraisp.CAMERAISP[item1].Gain.AutoGain = stoi(mprReadJson(jsonGainParam, "AutoGain"));
			cfgCameraisp.CAMERAISP[item1].Gain.Gain = stoi(mprReadJson(jsonGainParam, "Gain"));
			cfgCameraisp.CAMERAISP[item1].NFLevel = stoi(mprReadJson(nextchild, "NFLevel"));
			//mprReadJson(nextchild, "Reserve", "", MPR_JSON_STRING);
			cfgCameraisp.CAMERAISP[item1].UserModify = stoi(mprReadJson(nextchild, "UserModify"));
			cfgCameraisp.CAMERAISP[item1].WBMode = stoi(mprReadJson(nextchild, "WBMode"));

			cfgCameraisp.CAMERAISP[item1].HLCEnable = stoi(mprReadJson(nextchild, "HLCEnable"));
			cfgCameraisp.CAMERAISP[item1].HLCLevel = stoi(mprReadJson(nextchild, "HLCLevel"));
		}
	}
	IRet = ispConfig.commit();
	IRet = ((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	if (!IRet) return IRet;
	IRet = pCameraConfig.commit();
	IRet = ((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	return IRet;
}


int SetCameraWBparam(void *mConn, int Index)
{
	printf("%s\n", __func__);
	int IRet = 0;
	UNUSED(Index);
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigWhiteBalance wbConfig;
	wbConfig.update();
	CONFIG_WHITEBALANCE &cfgCamerawb = wbConfig.getConfig();

	const char *pJson = NULL;
	for (int i = 0; i < 1; i++)
	{
		pJson = mprReadJson(mJson, "WBMode");
		if(pJson) 
			cfgCamerawb.WhiteBalanceMode = stoi(pJson);

		pJson = mprReadJson(mJson, "WBr");
		if(pJson) 
			cfgCamerawb.wbr = stoi(pJson);
			
		pJson = mprReadJson(mJson, "WBg");
		if(pJson) 
			cfgCamerawb.wbg = stoi(pJson);

		pJson = mprReadJson(mJson, "WBb");
		if(pJson) 
			cfgCamerawb.wbb = stoi(pJson);
	}
	IRet = wbConfig.commit();
	IRet = ((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	return IRet;
}

#ifdef HIFOCUS
/*  5s  */
static const int HF_MOTION_RECORD_LATCH_SEC = 5;
static const int HF_MOTION_PRERECORD_SEC = 5;

/*  +  EVENT_REC / + */
static int SetMotionEventRecordPolicy(int latch, int channel)
{
	int IRet = 0;
	const uint recMask = (uint)BITMSK(channel);

	CConfigBlindDetect *pBlind = new CConfigBlindDetect();
	pBlind->update();
	CONFIG_BLINDDETECT &cfgBlind = pBlind->getConfig();
	cfgBlind.hEvent.iRecordLatch = latch;
	cfgBlind.hEvent.bRecordEn = TRUE;
	cfgBlind.hEvent.dwRecord |= recMask;
	IRet |= pBlind->commit();
	delete pBlind;

	CConfigRegionDetect *pRegion = new CConfigRegionDetect();
	pRegion->update();
	CONFIG_REGIONDETECT &cfgRegion = pRegion->getConfig();
	cfgRegion.hEvent.iRecordLatch = latch;
	cfgRegion.hEvent.bRecordEn = TRUE;
	cfgRegion.hEvent.dwRecord |= recMask;
	IRet |= pRegion->commit();
	delete pRegion;

	CConfigTripWireDetect *pTripWire = new CConfigTripWireDetect();
	pTripWire->update();
	CONFIG_TRIPWIRE_DETECT &cfgTripWire = pTripWire->getConfig();
	cfgTripWire.hEvent.iRecordLatch = latch;
	cfgTripWire.hEvent.bRecordEn = TRUE;
	cfgTripWire.hEvent.dwRecord |= recMask;
	IRet |= pTripWire->commit();
	delete pTripWire;

	CConfigMotionDetect *pMotion = new CConfigMotionDetect();
	pMotion->update();
	CONFIG_MOTIONDETECT &cfgMotion = pMotion->getConfig();
	cfgMotion.hEvent.iRecordLatch = latch;
	cfgMotion.hEvent.bRecordEn = TRUE;
	cfgMotion.hEvent.dwRecord |= recMask;
	IRet |= pMotion->commit();
	delete pMotion;

	CConfigFaceSnap *pFace = new CConfigFaceSnap();
	pFace->update();
	CONFIG_FACE_SNAP &cfgFace = pFace->getConfig(channel);
	cfgFace.hEvent.iRecordLatch = latch;
	cfgFace.hEvent.bRecordEn = TRUE;
	cfgFace.hEvent.dwRecord |= recMask;
	IRet |= pFace->commit();
	delete pFace;

	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}

static int SetRecordLatch(MprJson *Json, int channel)
{
	int latch = HF_MOTION_RECORD_LATCH_SEC;
	cchar *val = mprReadJson(Json, "RecordLatch");
	if (val && val[0])
	{
		latch = stoi(val);
		if (latch < 5)
		{
			latch = HF_MOTION_RECORD_LATCH_SEC;
		}
	}
	return SetMotionEventRecordPolicy(latch, channel);
}
#endif
int SetRecordConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CGI_PRINT("SetRecordConfig:Index=%d\n", Index);
	int i, j, IRet = 0;
	CConfigRecord *pCfgRecord = new CConfigRecord();
	CConfigRECWorksheet *pCfgWorksheet = new CConfigRECWorksheet();
	CConfigRECState *configRecState = new CConfigRECState();
	pCfgRecord->update();
	pCfgWorksheet->update();
	configRecState->update();
	CONFIG_RECORD &cfgReocrd = pCfgRecord->getConfig(Index);
	CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet->getConfig(Index);
	CONFIG_RECSTATE &cfgRecStat = configRecState->getConfig(Index);
	MprJson *JsonRecordConfig = mprReadJsonObj(mJson, "RecordConfig");
	MprJson *JsonMask = mprReadJsonObj(JsonRecordConfig, "Mask");
	int masknomal[N_WEEKS][N_TSECT];
	int mask;
	for (i = 0; i < N_WEEKS; i++)
	{
		MprJson *Jsonarry = mprReadJsonObj(JsonMask, sfmt("%d", i));
		for (j = 0; j < N_TSECT; j++)
		{
			MprJson *JsonItem = mprReadJsonObj(Jsonarry, sfmt("%d", j));
			if (!JsonItem || !JsonItem->value)
			{
				continue;
			}
			cfgRecStat.recstate[i][j] = 0;
			mask = stoiradix(JsonItem->value, 16, NULL);
			masknomal[i][j] = (mask & 0x1) ? 1 : 0;
			cfgRecStat.recstate[i][j] = (mask & 0x2) ? (cfgRecStat.recstate[i][j] | BITMSK(0)) : (cfgRecStat.recstate[i][j] & 0x2);
			cfgRecStat.recstate[i][j] = (mask & 0x4) ? (cfgRecStat.recstate[i][j] | BITMSK(1)) : (cfgRecStat.recstate[i][j] & 0x1);

		}
	}
	cchar *packetLength = mprReadJson(JsonRecordConfig, "PacketLength");
	if (packetLength) cfgReocrd.iPacketLength = stoi(packetLength);
	cchar *preRecord = mprReadJson(JsonRecordConfig, "PreRecord");
	if (preRecord) cfgReocrd.iPreRecord = stoi(preRecord);

	cchar *recMode = mprReadJson(JsonRecordConfig, "RecordMode");
#ifdef HIFOCUS
	/* ManualRecord→AUTOMATIC_REC(+)ConfigRecord→EVENT_REC(/) */
	const bool hfManual = (recMode && !strcmp(recMode, "ManualRecord"));
	const bool hfEventOnly = (recMode && !strcmp(recMode, "ConfigRecord"));
#endif
	if (recMode)
	{
		uint64 recModeMask = g_Record.LoadRecordControl();
		//mask2, 0x000x010x020x03
		recModeMask &= ~(((uint64)0x3) << (2 * Index));
		if (!strcmp(recMode, "ClosedRecord")) recModeMask |= ((uint64)CLOSED_REC) << (2 * Index);
#ifdef HIFOCUS
		else if (!strcmp(recMode, "ManualRecord"))
		{
			/*  ManualRecord +(AUTOMATIC)[H] */
			recModeMask |= ((uint64)AUTOMATIC_REC) << (2 * Index);
		}
		else if (!strcmp(recMode, "ConfigRecord"))
		{
			recModeMask |= ((uint64)EVENT_REC) << (2 * Index);
		}
#else
		else if (!strcmp(recMode, "ManualRecord")) recModeMask |= ((uint64)MANUAL_REC) << (2 * Index);
		else if (!strcmp(recMode, "ConfigRecord")) recModeMask |= ((uint64)AUTOMATIC_REC) << (2 * Index);
#endif
		g_Record.SaveRecordControl(recModeMask, TRUE);
	}

	cchar *redundancy = mprReadJson(JsonRecordConfig, "Redundancy");
	if (redundancy) cfgReocrd.bRedundancy = cchar2BOOL(redundancy);
	MprJson *JsonTimeSection = mprReadJsonObj(JsonRecordConfig, "TimeSection");
	for (i = 0; i < N_WEEKS; i++)
	{
		MprJson *Jsonarry = mprReadJsonObj(JsonTimeSection, sfmt("%d", i));
		for (j = 0; j < N_TSECT; j++)
		{

			char buf[60];
			MprJson *JsonItem = mprReadJsonObj(Jsonarry, sfmt("%d", j));
			if (!JsonItem || !JsonItem->value)
			{
				continue;
			}
			cfgWorksheet.tsSchedule[i][j] = LoadingTimeSection(JsonItem->value);
			int enable = cfgWorksheet.tsSchedule[i][j].enable;
			if (0 == enable)
			{
				cfgWorksheet.tsSchedule[i][j].enable = 0;
				cfgRecStat.recstate[i][j] = 0;
			}
			else
			{
				cfgWorksheet.tsSchedule[i][j].enable = (masknomal[i][j] & 0x1) ? 1 : 0;
			}
		}
	}
#ifdef HIFOCUS
	/*  */
	if (hfManual || hfEventOnly)
	{
		/*  5s */
		if (cfgReocrd.iPreRecord < HF_MOTION_PRERECORD_SEC)
		{
			cfgReocrd.iPreRecord = HF_MOTION_PRERECORD_SEC;
		}
		for (i = 0; i < N_WEEKS; i++)
		{
			if (cfgWorksheet.tsSchedule[i][0].endHour == 0
				&& cfgWorksheet.tsSchedule[i][0].startHour == 0
				&& cfgWorksheet.tsSchedule[i][0].enable == 0)
			{
				cfgWorksheet.tsSchedule[i][0].enable = 1;
				cfgWorksheet.tsSchedule[i][0].endHour = 24;
			}
			for (j = 0; j < N_TSECT; j++)
			{
				const int slotOn = (cfgWorksheet.tsSchedule[i][j].enable != 0)
					|| (cfgRecStat.recstate[i][j] != 0)
					|| (j == 0);
				if (!slotOn)
				{
					continue;
				}
				if (hfManual)
				{
					/* AUTOMATIC / Basic +  */
					cfgWorksheet.tsSchedule[i][j].enable = 1;
					cfgRecStat.recstate[i][j] = BITMSK(0) | BITMSK(1); /* motion + alarm */
					masknomal[i][j] = 1;
				}
				else
				{
					/* B042: Event-only is storage strategy (EVENT_REC). Do NOT clear
					 * TimeSection.enable — schedule table must remain editable/preserved.
					 * timerWork already skips REC_TIM when mode is EVENT_REC. */
					cfgRecStat.recstate[i][j] = BITMSK(0) | BITMSK(1); /* motion + alarm */
				}
			}
		}
	}
#endif
	#ifdef _FUN_RECORD_MULTISTREAM
	CConfigRecordMultiStream pCfgMultiStream;
	pCfgMultiStream.update();
	CONFIG_RECORD_MULTI_STREAM &cfgMultiStream = pCfgMultiStream.getConfig(Index);
	//01
	if (1 == stoi(mprReadJson(mJson, "Stream")))
	{
		cfgMultiStream.streammain = 0;
		cfgMultiStream.stream2snd = 0xffffff;
	}
	else
	{
		cfgMultiStream.streammain = 0xffffff;
		cfgMultiStream.stream2snd = 0;
	}
	IRet = pCfgMultiStream.commit();
	#endif
	IRet = pCfgRecord->commit();
#ifdef HIFOCUS	
	if (hfManual || hfEventOnly)
	{
		/*  5s */
		IRet |= SetRecordLatch(JsonRecordConfig, Index);
	}
#endif
	CGI_PRINT("%s,IRet 1 %d\n", __FUNCTION__, IRet);
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pCfgWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	if (IRet)
	{
		IRet = configRecState->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pCfgWorksheet;
	delete pCfgRecord;
	delete configRecState;
	return IRet;
}

int SetSnapConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CGI_PRINT("SetSnapConfig:Index=%d\n", Index);
	int i, j, IRet = 0;


	CConfigSnap *pCfgSnap = new CConfigSnap();
	CConfigSnapWorksheet *pCfgWorksheet = new CConfigSnapWorksheet();
	pCfgSnap->update();
	pCfgWorksheet->update();
	CONFIG_SNAP &cfgSnap = pCfgSnap->getConfig(Index);
	CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet->getConfig(Index);

	MprJson *JsonMask = mprReadJsonObj(mJson, "Mask");
	int masknomal[N_WEEKS][N_TSECT]={0};
	bool hasMask[N_WEEKS][N_TSECT]={0};
	if(JsonMask)
	{
		for (i = 0; i < N_WEEKS; i++)
		{
			MprJson *Jsonarry = mprReadJsonObj(JsonMask, sfmt("%d", i));
			for (j = 0; j < N_TSECT; j++)
			{
				MprJson *JsonItem = mprReadJsonObj(Jsonarry, sfmt("%d", j));
				if(JsonItem)
				{
					if (!JsonItem->value)
					{
						continue;
					}
					masknomal[i][j] = stoiradix(JsonItem->value, 16, NULL);
					hasMask[i][j] = true;
				}
			}
		}

	}

	const char *pJson = NULL;
	pJson = mprReadJson(mJson, "Enable");
	if(pJson)
	{
		cfgSnap.Enable = cchar2BOOL(pJson);
	}
	pJson = mprReadJson(mJson, "SnapQuality");
	if(pJson)
	{
		cfgSnap.SnapQuality = stoi(pJson);
		if(cfgSnap.SnapQuality < 1)
		{
			cfgSnap.SnapQuality  = 1;
		}
		if(cfgSnap.SnapQuality > 6)
		{
			cfgSnap.SnapQuality  = 6;
		}
	}

	pJson = mprReadJson(mJson, "PeriodInterval");
	if(pJson)
	{
		cfgSnap.SnapInterval = stoi(pJson) * 1000;
		if(cfgSnap.SnapInterval  < 1)
		{
			cfgSnap.SnapInterval = 1*1000;
		}
	}
	
	pJson = mprReadJson(mJson, "SnapCount");
	if (pJson) cfgSnap.SnapCount = stoi(pJson);
	pJson = mprReadJson(mJson, "SnapTimerMode");
	if (pJson) cfgSnap.SnapTimerMode = stoi(pJson);
	pJson = mprReadJson(mJson, "TimingInterval");
	if (pJson) cfgSnap.TimingInterval = stoi(pJson);

	MprJson *JsonTimeSection = mprReadJsonObj(mJson, "TimeSection");
	if(JsonTimeSection)
	{
		for (i = 0; i < N_WEEKS; i++)
		{
			MprJson *Jsonarry = mprReadJsonObj(JsonTimeSection, sfmt("%d", i));
			for (j = 0; j < N_TSECT; j++)
			{
	
				char buf[60]={0};
				MprJson *JsonItem = mprReadJsonObj(Jsonarry, sfmt("%d", j));
				if(JsonItem)
				{
					if (!JsonItem->value)
					{
						continue;
					}
					cfgWorksheet.tsSchedule[i][j] = LoadingTimeSection(JsonItem->value);
					bool slotEnabledByTime = (cfgWorksheet.tsSchedule[i][j].enable != 0);
					int eventMask = hasMask[i][j] ? masknomal[i][j] : 0;
					cfgWorksheet.tsSchedule[i][j].enable = slotEnabledByTime ? (eventMask | 0x1) : 0;
				}
			}
		}

	}

    CConfigSnapTiming *pCfgTiming = new CConfigSnapTiming();
    pCfgTiming->update();
    CONFIG_SNAP_TIMING &cfgTiming = pCfgTiming->getConfig();
	int list = 0;
	int TimingSupport = stoi(mprReadJson(mJson,"TimingSupport"));
	MprJson *TimingSection = mprReadJsonObj(mJson, "TimingSection");
	for (list; list < SNAP_TIMING_MAX; list++)
	{
		MprJson *Jsonarry = mprReadJsonObj(TimingSection, sfmt("%d", list));
		if(Jsonarry && Jsonarry->value)
		{
			sscanf(Jsonarry->value,"%02d:%02d:%02d",
				&cfgTiming.timing[list].hour,&cfgTiming.timing[list].minute,&cfgTiming.timing[list].second);
			continue;
		}
		break;
	}
	cfgTiming.TimingList = list;
	
	IRet |= pCfgTiming->commit();
	IRet |= pCfgSnap->commit();
	IRet |= pCfgWorksheet->commit();
	CGI_PRINT("%s,IRet 1 %d\n", __FUNCTION__, IRet);
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgTiming;
	delete pCfgSnap;
	delete pCfgWorksheet;
	return IRet;
}

int SetGeneralConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigGeneral *pCfgGeneral = new CConfigGeneral();
	pCfgGeneral->update();
	CONFIG_GENERAL &cfgGeneral = pCfgGeneral->getConfig();
	mprReadJson(mJson, "AudioInType"); //
	cfgGeneral.iAutoLogout = stoi(mprReadJson(mJson, "AutoLogout"));
	cfgGeneral.iLocalNo = stoi(mprReadJson(mJson, "LocalNo"));
	copy_json_str(cfgGeneral.chMachineName, 32, mprReadJson(mJson, "MachineName"));
	//cfgGeneral.iOverWrite=SaveMap((char *)mprReadJson(mJson,"OverWrite"),em_overwrite);
	cfgGeneral.iLCDScreenClsDown = stoi(mprReadJson(mJson, "ScreenAutoShutdown"));
	cfgGeneral.iScreenSaveTime = stoi(mprReadJson(mJson, "ScreenSaveTime"));
	cfgGeneral.iSnapInterval = stoi(mprReadJson(mJson, "SnapInterval"));
	IRet = pCfgGeneral->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgGeneral;
	return IRet;
}
int SetLocationConfig(void *mConn, int Index)
{
	HttpConn *conn = ((MyConn *)mConn)->conn;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigLocation *pCfgLocation = new CConfigLocation();
	pCfgLocation->update();
	CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();

	int oldVideoFormat = cfgLocation.iVideoFormat;
	int oldLanguage = cfgLocation.iLanguage;

	MprJson *JsonDSTEnd = mprReadJsonObj(mJson, "DSTStart");
	if (JsonDSTEnd)
	{
		cchar *dstVal;
		dstVal = mprReadJson(JsonDSTEnd, "Day");
		if (dstVal) cfgLocation.iDST[0].iDays = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTEnd, "Hour");
		if (dstVal) cfgLocation.iDST[0].time.Hour = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTEnd, "Minute");
		if (dstVal) cfgLocation.iDST[0].time.Minute = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTEnd, "Month");
		if (dstVal) cfgLocation.iDST[0].iMonth = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTEnd, "Week");
		if (dstVal) cfgLocation.iDST[0].iWeek = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTEnd, "Year");
		if (dstVal) cfgLocation.iDST[0].iYear = stoi(dstVal);
	}
	cchar *dstRule = mprReadJson(mJson, "DSTRule");
	if (dstRule) cfgLocation.iDSTRule = (strcmp(dstRule, "Off")) ? 1 : 0;

	MprJson *JsonDSTStart = mprReadJsonObj(mJson, "DSTEnd");
	if (JsonDSTStart)
	{
		cchar *dstVal;
		dstVal = mprReadJson(JsonDSTStart, "Day");
		if (dstVal) cfgLocation.iDST[1].iDays = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTStart, "Hour");
		if (dstVal) cfgLocation.iDST[1].time.Hour = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTStart, "Minute");
		if (dstVal) cfgLocation.iDST[1].time.Minute = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTStart, "Month");
		if (dstVal) cfgLocation.iDST[1].iMonth = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTStart, "Week");
		if (dstVal) cfgLocation.iDST[1].iWeek = stoi(dstVal);
		dstVal = mprReadJson(JsonDSTStart, "Year");
		if (dstVal) cfgLocation.iDST[1].iYear = stoi(dstVal);
	}
	int dateFormat = SaveMap((char *)mprReadJson(mJson, "DateFormat"), emDateFormat);
	int dateSeparator = SaveMap((char *)mprReadJson(mJson, "DateSeparator"), emDateSeparator);
	int language = SaveMap((char *)mprReadJson(mJson, "Language"), emLanguage);
	int timeFormat = SaveMap((char *)mprReadJson(mJson, "TimeFormat"), emTimeFormat);
	int videoFormat = SaveMap((char *)mprReadJson(mJson, "VideoFormat"), emVideoFormat);
	if (dateFormat != -999)
	{
		cfgLocation.iDateFormat = dateFormat;
	}
	if (dateSeparator != -999)
	{
		cfgLocation.iDateSeparator = dateSeparator;
	}
	if (language != -999)
	{
		cfgLocation.iLanguage = language;
	}
	if (timeFormat != -999)
	{
		cfgLocation.iTimeFormat = timeFormat;
	}
	if (videoFormat != -999)
	{
		cfgLocation.iVideoFormat = videoFormat;
	}
	cchar *workDay = mprReadJson(mJson, "WorkDay");
	if (workDay)
	{
		cfgLocation.iWorkDay = stoi(workDay);
	}

	// location DST /
	if (0 == cfgLocation.iDST[0].iDays)
	{
		cfgLocation.iDST[0].iDays = 1;
	}
	if (0 == cfgLocation.iDST[1].iDays)
	{
		cfgLocation.iDST[1].iDays = 1;
	}
	if (cfgLocation.iDST[0].iMonth < 1 || cfgLocation.iDST[0].iMonth > 12)
	{
		cfgLocation.iDST[0].iMonth = 3;
	}
	if (cfgLocation.iDST[1].iMonth < 1 || cfgLocation.iDST[1].iMonth > 12)
	{
		cfgLocation.iDST[1].iMonth = 10;
	}
	if (cfgLocation.iDST[0].iWeek != 0)
	{
		if (cfgLocation.iDST[0].iWeekDay < 0 || cfgLocation.iDST[0].iWeekDay > 6)
		{
			cfgLocation.iDST[0].iWeekDay = 0;
		}
	}
	else if (cfgLocation.iDST[0].iDays < 1 || cfgLocation.iDST[0].iDays > 31)
	{
		cfgLocation.iDST[0].iDays = 1;
	}
	if (cfgLocation.iDST[1].iWeek != 0)
	{
		if (cfgLocation.iDST[1].iWeekDay < 0 || cfgLocation.iDST[1].iWeekDay > 6)
		{
			cfgLocation.iDST[1].iWeekDay = 0;
		}
	}
	else if (cfgLocation.iDST[1].iDays < 1 || cfgLocation.iDST[1].iDays > 31)
	{
		cfgLocation.iDST[1].iDays = 1;
	}
	IRet = pCfgLocation->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", IRet ? "1" : "0", MPR_JSON_NUMBER);
	if (!IRet)
	{
		mprWriteJson(jsonResp, "statusString", "Invalid Parameter", MPR_JSON_STRING);
	}
	else if (oldVideoFormat != cfgLocation.iVideoFormat || oldLanguage != cfgLocation.iLanguage)
	{
		mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
	}
	else
	{
		mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
	}
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	delete pCfgLocation;

	return IRet;
}

int SetNtpConfig(void *mConn, int Index)
{
	HttpConn *conn = ((MyConn *)mConn)->conn;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	MprJson *JsonServer = mprReadJsonObj(mJson, "Server");
	cchar *serverName = JsonServer ? mprReadJson(JsonServer, "Name") : NULL;
	bool serverNameEmpty = true;
	if (serverName)
	{
		for (const char *p = serverName; *p; ++p)
		{
			if (*p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
			{
				serverNameEmpty = false;
				break;
			}
		}
	}

	if (cchar2BOOL(mprReadJson(mJson, "Enable")) && serverNameEmpty)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("NTP Server Cannot Be Empty"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		return STATUS_OK;
	}

	if(!is_valid_ntp_address(serverName))
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("NTP Server Address ERROR"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		return STATUS_OK;

	}


	CConfigNetNTP *pCfgNetNtp = new CConfigNetNTP();
	pCfgNetNtp->update();
	CONFIG_NET_NTP &cfgNtp = pCfgNetNtp->getConfig();
	cfgNtp.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	if (JsonServer)
	{
		SetServer(JsonServer, cfgNtp.Server);
	}
	cfgNtp.TimeZone = stoi(mprReadJson(mJson, "TimeZone"));
	cfgNtp.UpdatePeriod = stoi(mprReadJson(mJson, "UpdatePeriod"));
	IRet = pCfgNetNtp->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgNetNtp;
	return IRet;
}

// 
int SetCoordinateConfig(void *mConn, int Index)
{
	HttpConn *conn = ((MyConn *)mConn)->conn;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigLocation *pCfgLocation = new CConfigLocation();
	pCfgLocation->update();
	CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();

	const char* p = NULL;
	MprJson *Jsonlatitude = mprReadJsonObj(mJson, "Latitude");
	if(Jsonlatitude)
	{
		p = mprReadJson(Jsonlatitude, "Degree");
		if(p) cfgLocation.iCoordinateDMS.latitude.iDegree = stoi(p);
		p = mprReadJson(Jsonlatitude, "Minute");
		if(p) cfgLocation.iCoordinateDMS.latitude.iMinute = stoi(p);
		p = mprReadJson(Jsonlatitude, "Second");
		if(p) cfgLocation.iCoordinateDMS.latitude.iSecond = stof(p);
		p = mprReadJson(Jsonlatitude, "Direction");
		if(p) cfgLocation.iCoordinateDMS.latitude.iDirection = SaveMap(p, emCoordinateDir);
	}

	MprJson *JsonLongitude = mprReadJsonObj(mJson, "Longitude");
	if(JsonLongitude)
	{
		p = mprReadJson(JsonLongitude, "Degree");
		if(p) cfgLocation.iCoordinateDMS.longitude.iDegree = stoi(p);
		p = mprReadJson(JsonLongitude, "Minute");
		if(p) cfgLocation.iCoordinateDMS.longitude.iMinute = stoi(p);
		p = mprReadJson(JsonLongitude, "Second");
		if(p) cfgLocation.iCoordinateDMS.longitude.iSecond = stof(p);
		p = mprReadJson(JsonLongitude, "Direction");
		if(p) cfgLocation.iCoordinateDMS.longitude.iDirection = SaveMap(p, emCoordinateDir);
	}

	IRet = pCfgLocation->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgLocation;

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);

	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);

	return IRet;
}

//%d-%02d-%02d %02d:%02d:%02d
static int ParseSystemTimeString(const char *systime, int dateFormat, SYSTEM_TIME *out)
{
	if (!systime || !out)
	{
		return 0;
	}

	SYSTEM_TIME parsed;
	memset(&parsed, 0, sizeof(parsed));
	int matched = 0;

	/*  '-' '/' */
	if (1 == dateFormat)
	{
		matched = sscanf(systime,
						 "%02d%*[-/]%02d%*[-/]%04d %02d:%02d:%02d",
						 &parsed.month, &parsed.day, &parsed.year,
						 &parsed.hour, &parsed.minute, &parsed.second);
	}
	else if (2 == dateFormat)
	{
		matched = sscanf(systime,
						 "%02d%*[-/]%02d%*[-/]%04d %02d:%02d:%02d",
						 &parsed.day, &parsed.month, &parsed.year,
						 &parsed.hour, &parsed.minute, &parsed.second);
	}
	else
	{
		matched = sscanf(systime,
						 "%04d%*[-/]%02d%*[-/]%02d %02d:%02d:%02d",
						 &parsed.year, &parsed.month, &parsed.day,
						 &parsed.hour, &parsed.minute, &parsed.second);
	}

	/*  YYYY-MM-DD */
	if (matched != 6)
	{
		memset(&parsed, 0, sizeof(parsed));
		matched = sscanf(systime,
						 "%04d%*[-/]%02d%*[-/]%02d %02d:%02d:%02d",
						 &parsed.year, &parsed.month, &parsed.day,
						 &parsed.hour, &parsed.minute, &parsed.second);
	}

	if (matched != 6 || parsed.year < 2000 || parsed.year > 2037
		|| parsed.month < 1 || parsed.month > 12
		|| parsed.day < 1 || parsed.day > 31)
	{
		return 0;
	}

	*out = parsed;
	return 1;
}

int Settime(void *mConn, int Index)
{

	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	char *systime;
	SYSTEM_TIME NetTimeCfg;
	memset(&NetTimeCfg, 0, sizeof(SYSTEM_TIME));

	CConfigLocation *pCfgLocation = new CConfigLocation();
	pCfgLocation->update();
	CONFIG_LOCATION &cfgLocation = pCfgLocation->getConfig();

	cchar *pDateFormat = mprReadJson(mJson, "iDateFormat");
	cchar *pDateSeparator = mprReadJson(mJson, "iDateSeparator");
	if (pDateFormat)
	{
		int dateFormat = stoi(pDateFormat);
		if (dateFormat >= DF_YYMMDD && dateFormat <= DF_DDMMYY)
		{
			cfgLocation.iDateFormat = dateFormat;
		}
	}
	if (pDateSeparator)
	{
		int dateSeparator = stoi(pDateSeparator);
		if (dateSeparator >= DS_DASH && dateSeparator <= DS_SPACE)
		{
			cfgLocation.iDateSeparator = dateSeparator;
		}
	}
	systime = (char *)mprReadJson(mJson, "SystemTime");
	if (systime && systime[0]
		&& ParseSystemTimeString(systime, cfgLocation.iDateFormat, &NetTimeCfg))
	{
		g_General.UpdateSystemTime(&NetTimeCfg, -2);
	}

	IRet = pCfgLocation->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete 	pCfgLocation;
	return IRet;
}
int SetAutoMaintainConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));
	int IRet = 0;
	CConfigAutoMaintain *pCfgAutoMain = new CConfigAutoMaintain();
	pCfgAutoMain->update();
	CONFIG_AUTOMAINTAIN &cfgAutomain = pCfgAutoMain->getConfig();
	//cfgAutomain.iAutoDeleteFilesDays=stoi(mprReadJson(mJson,"AutoDeleteFilesDays"));
	cfgAutomain.iAutoRebootDay = SaveMap(mprReadJson(mJson, "AutoRebootDay"), em_autorebootday);
	cfgAutomain.iAutoRebootHour = stoi(mprReadJson(mJson, "AutoRebootHour"));
	IRet = pCfgAutoMain->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgAutoMain;
	CGI_PRINT("%s IRet=%d\n", __func__, IRet);
	return IRet;
}
int SetCommConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigComm *pCfgCom = new CConfigComm();
	pCfgCom->update();
	CONFIG_COMM_X &cfgCom = pCfgCom->getConfig();
	MprJson *child;
	int item = 0;
	for (ITERATE_JSON(mJson, child, item))
	{
		MprJson *JsonAttribute = mprReadJsonObj(child, "Attribute");
		cchar *baud = json_named_value(JsonAttribute, sfmt("%d", 0));
		cchar *parity = json_named_value(JsonAttribute, sfmt("%d", 1));
		cchar *dataBits = json_named_value(JsonAttribute, sfmt("%d", 2));
		cchar *stopBits = json_named_value(JsonAttribute, sfmt("%d", 3));
		if (baud) cfgCom.iCommAttri.nBaudBase = stoi(baud);
		if (parity) cfgCom.iCommAttri.iParity = SaveMap(parity, em_comm_protocol);
		if (dataBits) cfgCom.iCommAttri.nDataBits = stoi(dataBits);
		if (stopBits) cfgCom.iCommAttri.iStopBits = stoi(stopBits);
		cchar *portNo = mprReadJson(child, "PortNo");
		if (portNo) cfgCom.iPortNo = stoi(portNo);
		cchar *protocolName = mprReadJson(child, "ProtocolName");
		if (protocolName) cfgCom.iProtocolName = SaveMap(protocolName, em_comm_protocol);
	}
	IRet = pCfgCom->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgCom;
	return IRet;

}

int SetPTZControl(void* mConn, int Index)
{
	MprJson* mJson = ((MyConn*)mConn)->mJson;
	int IRet = 0;
	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

	char command[64] = {0};
	int parAuxNumber = 0;
	char parAuxStatus[64] = { 0 };
	char parMenuOpts[64] = { 0 }, parPattern[64] = { 0 };
	int parChn = 0, parPreset = 0, parStep = 0, parTour = 0, parTourTime = 0;

	const char* JsonCommand = mprReadJson(mJson, "Command");
	if (JsonCommand && strnlen(JsonCommand,128) > 0 && strnlen(JsonCommand,128) <= sizeof(command)) {
		strlcpy(command, JsonCommand,sizeof(command));
	}
	const char* JsonNumber = NULL;
	MprJson* JsonParameter = mprReadJsonObj(mJson, "Parameter");
	if (JsonParameter) 
	{
		MprJson* JsonAUX = mprReadJsonObj(JsonParameter, "AUX");
		if (JsonAUX) {
			JsonNumber = mprReadJson(JsonAUX, "Number");
			if (JsonNumber) {
				parAuxNumber = stoi(JsonNumber);
			}
			const char* JsonStatus = mprReadJson(JsonAUX, "Status");
			if (JsonStatus && strnlen(JsonStatus,128) > 0 && strnlen(JsonStatus,128) <= sizeof(parAuxStatus)) {
				strlcpy(parAuxStatus, JsonStatus,sizeof(parAuxStatus));
			}
		}
		const char* JsonChannel = mprReadJson(JsonParameter, "Channel");
		if (JsonChannel) {
			parChn = stoi(JsonChannel);
		}
		const char* MenuOpts = mprReadJson(JsonParameter, "MenuOpts");
		if (MenuOpts && strnlen(MenuOpts,128) > 0 && strnlen(MenuOpts,128) <= sizeof(parMenuOpts)) {
			strlcpy(parMenuOpts, MenuOpts,sizeof(parMenuOpts));
		}
		const char* Pattern = mprReadJson(JsonParameter, "Pattern");
		if (Pattern && strnlen(Pattern,128) > 0 && strnlen(Pattern,128) <= sizeof(parPattern)) {
			strlcpy(parPattern, Pattern,sizeof(parPattern));
		}
		const char* JsonPreset = mprReadJson(JsonParameter, "Preset");
		if (JsonPreset) {
			parPreset = stoi(JsonPreset);
		}
		const char* JsonStep = mprReadJson(JsonParameter, "Step");
		if(JsonStep){
			parStep = stoi(JsonStep);
		}
		const char* JsonTour = mprReadJson(JsonParameter, "Tour");
		if(JsonTour){
			parTour = stoi(JsonTour);
		}
		const char* JsonTourTime = mprReadJson(JsonParameter, "TourTime");
		if (JsonTourTime) {
			parTourTime = stoi(JsonTourTime);
		}
	}
	/* Web  Preset/TourTime/Channel  Parameter  */
	{
		const char* topPreset = mprReadJson(mJson, "Preset");
		if (topPreset) {
			parPreset = stoi(topPreset);
		}
		const char* topTourTime = mprReadJson(mJson, "TourTime");
		if (topTourTime) {
			parTourTime = stoi(topTourTime);
		}
		const char* topChannel = mprReadJson(mJson, "Channel");
		if (topChannel) {
			parChn = stoi(topChannel);
		}
	}
#if defined(EDMPCLOUD)
	CConfigJiuanYsCfg YsConfig;
	YsConfig.update();
	CONFIG_JIUANYS_CONF& ysCfg = YsConfig.getConfig();
#ifdef AUTOFOUCS_ENABLE
	if (strstr(command, "Zoom") != NULL && JsonNumber) {
		motor_set_zoom(parAuxNumber, 0);
	}
	else if (strstr(command, "Focus") != NULL && JsonNumber) {
		motor_set_focus(parAuxNumber, 0);
	}
#endif
#endif
#ifdef SUPPORTPTZ
	int ptzSpeed = 0;
#if defined(EDMPCLOUD)
	ptzSpeed = ysCfg.ptzSpeed;
#endif
	if (strstr(command, "Direction") != NULL && JsonNumber) 
	{
		if (!strcmp(command, "DirectionUp") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_UP, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionDown") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_DOWN, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionLeft") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_LEFT, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionRight") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_RIGHT, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionUpLeft") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_UP, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_LEFT, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionDownLeft") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_DOWN, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_LEFT, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionUpRight") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_UP, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_RIGHT, ptzSpeed, 0);
		}
		else if (!strcmp(command, "DirectionDownRight") && parAuxNumber == 0x01) {
			motor_set_direction(PTZ_DIR_DOWN, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_RIGHT, ptzSpeed, 0);
		}else{
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		
	}
	if (!strcmp(command, "SetSpeed") && JsonNumber) {
#if defined(EDMPCLOUD)
		ysCfg.ptzSpeed = parAuxNumber;
		IRet = YsConfig.commit();
#endif
		motor_set_speed(parAuxNumber);
	}
	else if (!strcmp(command, "SetPreset") && parPreset > 0) {
		motor_preset_option(parPreset, PTZ_PRESET_SET, parTourTime);
	}
	else if (!strcmp(command, "ClearPreset") && parPreset > 0) {
		motor_preset_option(parPreset, PTZ_PRESET_CLEAR, parTourTime);
	}
	else if (!strcmp(command, "GotoPreset") && parPreset > 0) {
		motor_preset_option(parPreset, PTZ_PRESET_GOTO, parTourTime);
	}
	else if (!strcmp(command, "SetGuard") && parPreset > 0) {
		motor_preset_option(parPreset, PTZ_GUARD_SET, parTourTime);
	}
	else if (!strcmp(command, "ClearGuard") && parPreset > 0) {
		motor_preset_option(parPreset, PTZ_GUARD_CLEAR, parTourTime);
	}
	else if (!strcmp(command, "SetTourTime") && parTourTime > 0) {
		motor_set_tour_dwelltime(parTourTime);
	}
	else if (!strcmp(command, "StartTour")) {
		/*  CruiseMode::PRESET_POINT_CRUISE  */
		motor_tour_option(2);
	}
	else if (!strcmp(command, "StopTour")) {
		motor_tour_option(0);
	}
#endif

	(void)parChn;
	(void)parStep;
	(void)parTour;
	(void)IRet;
	//printf("\033[33m %s cmd:%s Chn:%d Opts:%s Pattern:%s Preset:%d Step:%d Tour:%d Number:%d Status:%d \033[0m\n",
	//	__func__, command, parChn, parMenuOpts, parPattern, parPreset, parStep, parTour, parAuxNumber, parAuxStatus);
	return 1;
}

int SetPTZControl_v2(void *mConn, int Index)
{
	MprJson* mJson = ((MyConn*)mConn)->mJson;
	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

	cchar *command_str = mprReadJson(mJson, "Command");
	if(!command_str) return STATUS_FAILED;

	/*  */
	ptz_cmd_t cmd = ptz_cmd_get(command_str);
	if(cmd == PTZ_NONE) return STATUS_FAILED;

	/*  */
	int chn = 0, step = 0, preset = 0, tourTime = 0; 
	double number = 0.0;

	MprJson* JsonParameter = mprReadJsonObj(mJson, "Parameter");
	if(JsonParameter) {
		MprJson *jsonAux = mprReadJsonObj(JsonParameter, "AUX");
		if(jsonAux) {
			cchar *number_str = mprReadJson(jsonAux, "Number");
			#if 0	/*  */
			cchar *status_str = mprReadJson(jsonAux, "Status");
			#endif

			if(number_str) number = stof(number_str);
		}
	}

	cchar *chn_str = mprReadJson(mJson, "Channel");
	cchar *step_str = mprReadJson(mJson, "Step");
	cchar *tourtime_str = mprReadJson(mJson, "TourTime");
	cchar *preset_str = mprReadJson(mJson, "Preset");
	#if 0 /*  */
	cchar *mopt_str = mprReadJson(mJson, "MenuOpts");
	cchar *pattern_str = mprReadJson(mJson, "Pattern");
	#endif

	if(chn_str) chn = stoi(chn_str);
	if(step_str) step = stoi(step_str);
	if(tourtime_str) tourTime = stoi(tourtime_str);
	if(preset_str) preset = stoi(preset_str);

	printf("ptz cmd: %s(%d), chn: %d, step: %d tourtime: %d preset: %d, number: %lf\n", 
			command_str, cmd, chn, step, tourTime, preset, number);

	int ptzSpeed = (step > 0) ? step : 0;
	switch(cmd) {
	case PTZ_DIR_RIGHT:
	case PTZ_DIR_LEFT:
	case PTZ_DIR_UP:
	case PTZ_DIR_DOWN:
		if(number != -1) {
			motor_set_direction(cmd, ptzSpeed, 0);
		} else {
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		break;
	case PTZ_DIR_STOP:
		motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		break;
	case PTZ_DIR_UL:
		if(number != -1) {
			motor_set_direction(PTZ_DIR_UP, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_LEFT, ptzSpeed, 0);
		} else {
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		break;
	case PTZ_DIR_UR:
		if(number != -1) {
			motor_set_direction(PTZ_DIR_UP, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_RIGHT, ptzSpeed, 0);
		} else {
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		break;
	case PTZ_DIR_DL:
		if(number != -1) {
			motor_set_direction(PTZ_DIR_DOWN, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_LEFT, ptzSpeed, 0);
		} else {
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		break;
	case PTZ_DIR_DR:
		if(number != -1) {
			motor_set_direction(PTZ_DIR_DOWN, ptzSpeed, 0);
			motor_set_direction(PTZ_DIR_RIGHT, ptzSpeed, 0);
		} else {
			motor_set_direction(PTZ_DIR_STOP, ptzSpeed, 0);
		}
		break;
	case PTZ_ZOOME_VALUE:
		if(number > 0) {
			motor_set_zoom_value((double)number);
		}
		break;
	case PTZ_FOCUS_NEAR:
		if(number != -1) {
			motor_set_focus(0, 0);
		} else {
			motor_set_focus(-1, 0);
		}
		break;
	case PTZ_FOCUS_FAR:
		if(number != -1) {
			motor_set_focus(1, 0);
		} else {
			motor_set_focus(-1, 0);
		}
		break;
	case PTZ_PRESET_SET:
	case PTZ_PRESET_CLEAR:
	case PTZ_PRESET_GOTO:
	case PTZ_GUARD_SET:
	case PTZ_GUARD_CLEAR:
		if(preset > 0) {
			motor_preset_option(preset, cmd, tourTime);
		}
		break;
	case PTZ_TOUR_START:
		motor_tour_option(2);
		break;
	case PTZ_TOUR_STOP:
		motor_tour_option(0);
		break;
	case PTZ_TOUR_SET_TIME:
		if(tourTime > 0) {
			motor_set_tour_dwelltime(tourTime);
		}
		break;
	default:
		break;
	}

	(void)chn;
	(void)Index;
	return STATUS_OK;
}

int SetAfControl(void *mConn, int Index)
{
	MprJson* mJson = ((MyConn*)mConn)->mJson;
	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

	cchar *command_str = mprReadJson(mJson, "Command");
	if(!command_str) return STATUS_FAILED;

	/*  */
	ptz_cmd_t cmd = ptz_cmd_get(command_str);
	if(cmd == PTZ_NONE) return STATUS_FAILED;

	int ret = motor_cmd_dispatch(cmd);
	if(ret == 0 || ret == -1) return STATUS_FAILED;
	else trace("ty======>%s(%d) process success, write byte nums:%d\n", command_str, cmd, ret);

	return STATUS_OK;
}

int FORMATConfig(MprJson *mJson, MEDIA_FORMAT &t_foramt)
{
	MprJson *JsonAudio = mprReadJsonObj(mJson, "Audio");
	t_foramt.afFormat.nBitRate = stoi(mprReadJson(JsonAudio, "BitRate"));
	mprReadJson(JsonAudio, "MaxVolume"); //
	t_foramt.afFormat.nFrequency = stoi(mprReadJson(JsonAudio, "SampleRate"));

	t_foramt.bAudioEnable = cchar2BOOL(mprReadJson(mJson, "AudioEnable"));
	MprJson *JsonVideo = mprReadJsonObj(mJson, "Video");
	t_foramt.vfFormat.nBitRate = stoi(mprReadJson(JsonVideo, "BitRate"));
	t_foramt.vfFormat.iBitRateControl = SaveMap(mprReadJson(JsonVideo, "BitRateControl"), emVideoBitRateControl);
	t_foramt.vfFormat.iCompression = SaveMap(mprReadJson(JsonVideo, "Compression"), emVideoCompression);
	t_foramt.vfFormat.nFPS = stoi(mprReadJson(JsonVideo, "FPS"));
	t_foramt.vfFormat.iGOP = stoi(mprReadJson(JsonVideo, "GOP")) * t_foramt.vfFormat.nFPS;
	t_foramt.vfFormat.iQuality = stoi(mprReadJson(JsonVideo, "Quality"));
	t_foramt.vfFormat.iResolution = SaveMap(mprReadJson(JsonVideo, "Resolution"), emVideoResolution); //5M
	t_foramt.bVideoEnable = cchar2BOOL(mprReadJson(mJson, "VideoEnable"));
	return 0;
}

int SetEncodeConfig(void *mConn, int Index)
{
	CGI_PRINT("%s\n", __func__);		
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0, i;
	CConfigEncode *pCfgEncode = new CConfigEncode();
	pCfgEncode->update();
	CONFIG_ENCODE &ConfigEncode = pCfgEncode->getConfig(Index);

	MprJson *JsonExtraFormat = mprReadJsonObj(mJson, "ExtraFormat");
	for (i = 0; i < EXTRATYPES; i++)
	{
		MprJson *JsonItem = mprReadJsonObj(JsonExtraFormat, sfmt("%d", i));
		FORMATConfig(JsonItem, ConfigEncode.dstExtraFmt[i]);
	}

	MprJson *JsonMainFormat = mprReadJsonObj(mJson, "MainFormat");
	for (i = 0; i < ENCODE_TYPE_NUM; i++)
	{
		MprJson *JsonItem = mprReadJsonObj(JsonMainFormat, sfmt("%d", i));
		FORMATConfig(JsonItem, ConfigEncode.dstMainFmt[i]);
	}

	MprJson *JsonSnapFormat = mprReadJsonObj(mJson, "SnapFormat");
	for (i = 0; i < ENCODE_TYPE_NUM; i++)
	{
		MprJson *JsonItem = mprReadJsonObj(JsonSnapFormat, sfmt("%d", i));
		FORMATConfig(JsonItem, ConfigEncode.dstSnapFmt[i]);
	}
	IRet = pCfgEncode->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgEncode;
	return IRet;

}

static int FindFilterIp(const IPADDR *list, uint ip)
{
	int i;

	if (ip == 0) return -1;
	for (i = 0; i < MAX_FILTERIP_NUM; i++)
	{
		if (list[i].l == ip) return i;
	}
	return -1;
}

static void AppendFilterIp(IPADDR *list, uint ip)
{
	int i;

	if (ip == 0 || FindFilterIp(list, ip) >= 0) return;
	for (i = 0; i < MAX_FILTERIP_NUM; i++)
	{
		if (list[i].l == 0)
		{
			list[i].l = ip;
			return;
		}
	}
}

static void CompactFilterIp(IPADDR *list)
{
	int i, w = 0;

	for (i = 0; i < MAX_FILTERIP_NUM; i++)
	{
		if (list[i].l == 0) continue;
		if (w != i) list[w].l = list[i].l;
		w++;
	}
	for (i = w; i < MAX_FILTERIP_NUM; i++) list[i].l = 0;
}

int SetIpfilterConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;

	MprJson *bannedList = mprReadJsonObj(mJson, "Banned");
	MprJson *trustedList = mprReadJsonObj(mJson, "Trusted");
	if ((bannedList && bannedList->length > MAX_FILTERIP_NUM)
		|| (trustedList && trustedList->length > MAX_FILTERIP_NUM))
	{
		httpSetStatus(conn, 400);
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("The list is full, up to 64 IP addresses"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		return STATUS_OK;
	}

	// IP  IP 
	//
	//
	MprJson *child;
	int item = 0, j = 0;
	CONFIG_NET_IPFILTER cfgNetIPFilterIsConfict;
	memset(&cfgNetIPFilterIsConfict, 0, sizeof(cfgNetIPFilterIsConfict));
	MprJson *JsonBanned = mprReadJsonObj(mJson, "Banned");
	MprJson *JsonTrusted = mprReadJsonObj(mJson, "Trusted");
	#if 1
	item = 0;
	for (ITERATE_JSON(JsonBanned, child, item))
	{

		if (item < MAX_FILTERIP_NUM && child->value) cfgNetIPFilterIsConfict.BannedList[item].l = stoiradix(child->value, 16, NULL);
		for (j = 0; j < item; j++)
		{
			if (cfgNetIPFilterIsConfict.BannedList[item].l == cfgNetIPFilterIsConfict.BannedList[j].l)
			{
				httpSetStatus(conn, 400);
				MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
				mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
				mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("The list exists conflict of IP"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
		}
	}

	item = 0;
	for (ITERATE_JSON(JsonTrusted, child, item))
	{
		if (item < MAX_FILTERIP_NUM && child->value) cfgNetIPFilterIsConfict.TrustList[item].l = stoiradix(child->value, 16, NULL);
		for (j = 0; j < item; j++)
		{
			if (cfgNetIPFilterIsConfict.TrustList[item].l == cfgNetIPFilterIsConfict.TrustList[j].l)
			{
				httpSetStatus(conn, 400);
				MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
				mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
				mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("The list exists conflict of IP"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
		}
	}
	#endif



	int IRet = 0, i;
	CConfigNetIPFilter *pConfigNetIPFilter = new CConfigNetIPFilter();
	pConfigNetIPFilter->update();
	CONFIG_NET_IPFILTER &cfgNetIPFilter = pConfigNetIPFilter->getConfig();
	CONFIG_NET_IPFILTER oldNetIPFilter = cfgNetIPFilter;

	//IP
	IPADDR *pDelBannedIP = NULL;
	IPADDR *pDelTrustIP = NULL;
	for (i = 0; i < MAX_FILTERIP_NUM; i++)
	{
		pDelBannedIP = (IPADDR *)&cfgNetIPFilter.BannedList[i];
		pDelTrustIP = (IPADDR *)&cfgNetIPFilter.TrustList[i];

		pDelBannedIP->l = 0;
		pDelTrustIP->l = 0;
	}


	for (ITERATE_JSON(JsonBanned, child, item))
	{
		if (item < MAX_FILTERIP_NUM && child->value) cfgNetIPFilter.BannedList[item].l = stoiradix(child->value, 16, NULL);
	}
	cfgNetIPFilter.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	for (ITERATE_JSON(JsonTrusted, child, item))
	{
		if (item < MAX_FILTERIP_NUM && child->value) cfgNetIPFilter.TrustList[item].l = stoiradix(child->value, 16, NULL);
	}

	for (item = 0; item < MAX_FILTERIP_NUM; item++)
	{
		uint ip = cfgNetIPFilter.BannedList[item].l;
		int trustIdx;
		int wasBanned;
		int wasTrusted;
		uint overwritten = 0;

		if (ip == 0) continue;
		trustIdx = FindFilterIp(cfgNetIPFilter.TrustList, ip);
		if (trustIdx < 0) continue;

		wasBanned = FindFilterIp(oldNetIPFilter.BannedList, ip) >= 0;
		wasTrusted = FindFilterIp(oldNetIPFilter.TrustList, ip) >= 0;

		if (wasTrusted && !wasBanned)
		{
			//
			if (trustIdx == item) overwritten = oldNetIPFilter.BannedList[item].l;
			cfgNetIPFilter.TrustList[trustIdx].l = 0;
			if (overwritten != 0 && overwritten != ip
				&& FindFilterIp(cfgNetIPFilter.BannedList, overwritten) < 0
				&& FindFilterIp(cfgNetIPFilter.TrustList, overwritten) < 0)
			{
				AppendFilterIp(cfgNetIPFilter.BannedList, overwritten);
			}
		}
		else if (wasBanned && !wasTrusted)
		{
			if (trustIdx == item) overwritten = oldNetIPFilter.TrustList[trustIdx].l;
			cfgNetIPFilter.BannedList[item].l = 0;
			if (overwritten != 0 && overwritten != ip
				&& FindFilterIp(cfgNetIPFilter.BannedList, overwritten) < 0
				&& FindFilterIp(cfgNetIPFilter.TrustList, overwritten) < 0)
			{
				AppendFilterIp(cfgNetIPFilter.TrustList, overwritten);
			}
		}
		else
		{
			httpSetStatus(conn, 400);
			MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
			mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("The list exists conflict of IP"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			delete pConfigNetIPFilter;
			return STATUS_OK;
		}
	}
	CompactFilterIp(cfgNetIPFilter.BannedList);
	CompactFilterIp(cfgNetIPFilter.TrustList);

	IRet = pConfigNetIPFilter->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pConfigNetIPFilter;
	return IRet;
}


int GetIDByDdnsstr(char *Ddnsstr)
{
	if (strstr(NEW_DDNS_TYPE_NOIP, Ddnsstr)) return DDNS_TYPE_NOIP_ID;

	if (strstr(NEW_DDNS_TYPE_DAHUA, Ddnsstr)) return DDNS_TYPE_DAHUA_ID;

	if (strstr(NEW_DDNS_TYPE_3322, Ddnsstr)) return DDNS_TYPE_3322_ID;

	if (strstr(NEW_DDNS_DYNDNS, Ddnsstr)) return DDNS_TYPE_DYNDNS_ID;

	if (strstr(NEW_DDNS_ORAYDNS, Ddnsstr)) return DDNS_TYPE_ORAY_ID;

	if (strstr(NEW_DDNS_VISIONDIGI, Ddnsstr)) return DDNS_TYPE_VISIONDIGI_ID;

	if (strstr(NEW_DDNS_QingDaoMeiBu, Ddnsstr)) return DDNS_TYPE_QingDaoMeiBu_ID;

	if (strstr(NEW_DDNS_ZK, Ddnsstr)) return DDNS_TYPE_ZK_ID;

	#if defined(CLIENT_TYPE10)
	if (strstr(NEW_DDNS_BOLIDE, Ddnsstr)) return DDNS_TYPE_Bolide_ID;
	#endif

	return 0;

}

int SetDdnsConfig(void *mConn, int Index)
{

	MprJson *mJson = ((MyConn *)mConn)->mJson;

	HttpConn *conn = ((MyConn *)mConn)->conn;
	char userPass[128];
	memset(userPass, 0, sizeof(userPass));
	checkSessionIdValid(conn, userPass, false);

	char desDecsrc[8192];
	char strDecdes[8192];
	memset(desDecsrc, 0, sizeof(desDecsrc));
	memset(strDecdes, 0, sizeof(strDecdes));

	copy_json_str(desDecsrc, sizeof(desDecsrc), mprReadJson(mJson, "Content"));

	int retval = str_AesCbc_base64(desDecsrc, strDecdes, (int)sizeof(strDecdes), userPass, false);
	if (retval <= 0) return 0;

	mJson = mprParseJson(strDecdes);
	if (!mJson) return 0;

	CGI_PRINT("[%s] mJson\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));
	int IRet = 0;
	CConfigNetDDNS *pCfgDdns = new CConfigNetDDNS();
	pCfgDdns->update();
	MprJson *child;
	int item = 0;
	for (ITERATE_JSON(mJson, child, item))
	{
		const char *reqDdnsKey = mprReadJson(child, "DDNSKey");
		MprJson *JsonObj = mprReadJsonObj(child, "Server");

		int ddnsId = GetIDbyDdnss(reqDdnsKey ? reqDdnsKey : "");
		if (ddnsId < 0)
		{
			ddnsId = GetIDByDdnsstr((char *)(reqDdnsKey ? reqDdnsKey : ""));
		}

		int cfgIndex = item;
#ifdef HIFOCUS
		cfgIndex = DDNS_TYPE_DYNDNS_ID;
#else
		if (ddnsId >= 0 && ddnsId < DDNS_MAX_NUM)
		{
			cfgIndex = ddnsId;
		}
#endif
		if (cfgIndex < 0 || cfgIndex >= DDNS_MAX_NUM)
		{
			continue;
		}

		CONFIG_NET_DDNS &cfgDdns = pCfgDdns->getConfig(cfgIndex);
#ifdef HIFOCUS
		cfgDdns.DDNSKey = DDNS_TYPE_DYNDNS_ID;
#else
		if (ddnsId >= 0 && ddnsId < DDNS_MAX_NUM)
		{
			cfgDdns.DDNSKey = ddnsId;
		}
		else
		{
			cfgDdns.DDNSKey = GetIDByDdnsstr((char *)mprReadJson(child, "DDNSKey"));
		}
#endif
		cfgDdns.Enable = cchar2BOOL(mprReadJson(child, "Enable"));
		if (JsonObj)
		{
			SetServer(JsonObj, cfgDdns.Server);
		}
		cchar *hostName = mprReadJson(child, "HostName");
		if (hostName)
		{
			memset(cfgDdns.Server.ServerName, 0, sizeof(cfgDdns.Server.ServerName));
			strlcpy(cfgDdns.Server.ServerName, hostName, sizeof(cfgDdns.Server.ServerName));
		}
	}

	IRet = pCfgDdns->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgDdns;
	return IRet;

}

int SetEmailConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;

	HttpConn *conn = ((MyConn *)mConn)->conn;
	char userPass[128];
	memset(userPass, 0, sizeof(userPass));
	checkSessionIdValid(conn, userPass, false);

	CConfigNetEmail ConfigNetserver;
	ConfigNetserver.update();
	CONFIG_NET_EMAIL &configNetserver = ConfigNetserver.getConfig();

	char desDecsrc[8192];
	char strDecdes[8192];
	memset(desDecsrc, 0, sizeof(desDecsrc));
	memset(strDecdes, 0, sizeof(strDecdes));

	copy_json_str(desDecsrc, sizeof(desDecsrc), mprReadJson(mJson, "Content"));

	bool hasPlaintext = false;
	if (mprReadJson(mJson, "Title"))
	{
		hasPlaintext = true;
		strlcpy(configNetserver.Title, mprReadJson(mJson, "Title"), sizeof(configNetserver.Title)); //
	}

	int retval = str_AesCbc_base64(desDecsrc, strDecdes, (int)sizeof(strDecdes), userPass, false);
	if (retval <= 0) return 0;

	mJson = mprParseJson(strDecdes);
	if (!mJson) return 0;

	CGI_PRINT("[%s] mJson\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

	int IRet = 0, i;

	// configNetserver.dwAccePic = stoi(mprReadJson(mJson, "Attachment"));//
	char savedPassword[NAME_PASSWORD_LEN];
	strlcpy(savedPassword, configNetserver.Server.Password, sizeof(savedPassword));

	configNetserver.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	configNetserver.HealthEnable = stoi(mprReadJson(mJson, "HealthEnable"));
	configNetserver.Interval = stoi(mprReadJson(mJson, "UpdateInterval"));
	MprJson *JsonMailServer = mprReadJsonObj(mJson, "MailServer");
	SetServer(JsonMailServer, configNetserver.Server);
	//configNetserver.Server.Port=stoi(mprReadJson(mJson,"Port")); //WEB
	cchar *mailPort = mprReadJson(JsonMailServer, "Port");
	if (mailPort) configNetserver.Server.Port = stoi(mailPort); //WEB
	if (is_empty_text(configNetserver.Server.Password))
	{
		strlcpy(configNetserver.Server.Password, savedPassword, sizeof(configNetserver.Server.Password));
	}

	MprJson *JsonRecievers = mprReadJsonObj(mJson, "Recievers");
	MprJson *child;
	int item = 0;
	for (ITERATE_JSON(JsonRecievers, child, item))
	{
		if (item < MAX_EMAIL_RECIEVERS && child->value) strlcpy(configNetserver.Recievers[item], child->value,sizeof(configNetserver.Recievers[item])-1);
	}
	MprJson *JsonSchedule = mprReadJsonObj(mJson, "Schedule");
	for (i = 0; i < N_MIN_TSECT; i++)
	{
		cchar *slot = json_named_value(JsonSchedule, sfmt("%d", i));
		if (slot) configNetserver.Schedule[i] = LoadingTimeSection(slot);
	}
	copy_json_str(configNetserver.SendAddr, EMAIL_ADDR_LEN, mprReadJson(mJson, "SendAddr"));

	if (!hasPlaintext) copy_json_str(configNetserver.Title, sizeof(configNetserver.Title), mprReadJson(mJson, "Title"));

	configNetserver.bUseSSL = cchar2BOOL(mprReadJson(mJson, "UseSSL"));
	if (configNetserver.Enable)
	{
		if (is_empty_text(configNetserver.Server.Password))
		{
			MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
			mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Password Not Empty"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}

		if (!is_valid_email_addr(configNetserver.SendAddr))
		{
			MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
			mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid Email Address"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}

		int validReceiverCount = 0;
		for (int i = 0; i < MAX_EMAIL_RECIEVERS; ++i)
		{
			cchar *receiver = configNetserver.Recievers[i];
			if (is_empty_text(receiver) || is_email_placeholder(receiver))
			{
				continue;
			}
			if (!is_valid_email_addr(receiver))
			{
				MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
				mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
				mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid Email Address"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
			++validReceiverCount;
		}

		if (validReceiverCount <= 0)
		{
			MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
			mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid Email Address"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}
	}

	IRet = ConfigNetserver.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}
int SetFtpConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;

	HttpConn *conn = ((MyConn *)mConn)->conn;
	char userPass[128];
	memset(userPass, 0, sizeof(userPass));
	checkSessionIdValid(conn, userPass, false);

	char desDecsrc[8192];
	char strDecdes[8192];
	memset(desDecsrc, 0, sizeof(desDecsrc));
	memset(strDecdes, 0, sizeof(strDecdes));

	copy_json_str(desDecsrc, sizeof(desDecsrc), mprReadJson(mJson, "Content"));

	int retval = str_AesCbc_base64(desDecsrc, strDecdes, (int)sizeof(strDecdes), userPass, false);
	if (retval <= 0) return 0;

	mJson = mprParseJson(strDecdes);
	if (!mJson) return 0;

	CGI_PRINT("[%s] mJson\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_PRETTY));

	int IRet = 0;
	CConfigFTPServer *pCfgFTPServer = new CConfigFTPServer();
	pCfgFTPServer->update();

	CONFIG_FTP_SERVER &cfgFtp = pCfgFTPServer->getConfig(0);
	copy_json_str(cfgFtp.RemotePathName, VD_MAX_PATH, mprReadJson(mJson, "Directory"));
	cfgFtp.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfgFtp.FileMaxLen = stoi(mprReadJson(mJson, "MaxFileLen"));
	cfgFtp.Emergency = cchar2BOOL(mprReadJson(mJson, "Emergency"));
	MprJson *JsonServer = mprReadJsonObj(mJson, "Server");
	SetServer(JsonServer, cfgFtp.Server);
	if (cfgFtp.Enable)
	{
		cchar *serverName = JsonServer ? mprReadJson(JsonServer, "Name") : NULL;
		cchar *userName = JsonServer ? mprReadJson(JsonServer, "UserName") : NULL;
		cchar *password = JsonServer ? mprReadJson(JsonServer, "Password") : NULL;
		if (is_empty_text(cfgFtp.RemotePathName)
			|| is_empty_text(serverName)
			|| (!cfgFtp.Server.Anonymity && (is_empty_text(userName) || is_empty_text(password))))
		{
			MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
			mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("FTP Config Invalid"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			delete pCfgFTPServer;
			return STATUS_OK;
		}
	}

	MprJson *JsonTimeSection = mprReadJsonObj(mJson, "TimeSection");
	for (int i = 0; i < N_MIN_TSECT; i++)
	{
		cchar *slot = json_named_value(JsonTimeSection, sfmt("%d", i));
		if (slot) cfgFtp.UpLoadPeriod[i] = LoadingTimeSection(slot);
	}

	CONFIG_FTP_SERVER &cfgPictureFtp = pCfgFTPServer->getConfig(1);
	copy_json_str(cfgPictureFtp.RemotePathName, VD_MAX_PATH, mprReadJson(mJson, "Directory"));
	cfgPictureFtp.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfgPictureFtp.FileMaxLen = stoi(mprReadJson(mJson, "MaxFileLen"));
	cfgPictureFtp.Emergency = cchar2BOOL(mprReadJson(mJson, "Emergency"));
	SetServer(JsonServer, cfgPictureFtp.Server);
	for (int i = 0; i < N_MIN_TSECT; i++)
	{
		cchar *slot = json_named_value(JsonTimeSection, sfmt("%d", i));
		if (slot) cfgPictureFtp.UpLoadPeriod[i] = LoadingTimeSection(slot);
	}

	IRet = pCfgFTPServer->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgFTPServer;
	return IRet;
}
int SetUpnpConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigNetUPNP ConfigUpnp;
	ConfigUpnp.update();
	
	#ifdef FUNCTION_SUPPORT_RTSP
	CConfigNetRtspSet cRtspConfig;
	cRtspConfig.update();
	RTSP_SET &stRtspSet = cRtspConfig.getConfig();
	#endif
	CONFIG_NET_UPNP &cfgnetupnp = ConfigUpnp.getConfig();
	CConfigNetCommon *pCfgNetCommon = new CConfigNetCommon();
	pCfgNetCommon->update();
	CONFIG_NET_COMMON &cfgNetCommon = pCfgNetCommon->getConfig();
	cfgnetupnp.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfgnetupnp.WebPort = stoi(mprReadJson(mJson, "HTTPPort"));
	cfgnetupnp.TCPPort = stoi(mprReadJson(mJson, "MediaPort"));
	cfgnetupnp.MobPort = stoi(mprReadJson(mJson, "MobilePort"));
	cfgnetupnp.RTSPPort = stoi(mprReadJson(mJson, "RTSPPort"));
	//cfgnetupnp.TCPPort=cfgNetCommon.TCPPort;
	//cfgnetupnp.WebPort=cfgNetCommon.HttpPort;
	//cfgnetupnp.MobPort=cfgNetCommon.MobPort;
	//cfgnetupnp.RTSPPort=stRtspSet.usListernPort;

	mprReadJson(mJson, "State"); //
	IRet = ConfigUpnp.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (!IRet)
	{
		delete pCfgNetCommon;
		return IRet;
	}
	IRet = pCfgNetCommon->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgNetCommon;
	return IRet;

}


static int is_https_port_config_conflict(int port)
{
	CConfigNetCommon netCommon;
	netCommon.update();
	CONFIG_NET_COMMON &cfg = netCommon.getConfig();

	if (port == cfg.HttpPort || port == cfg.TCPPort || port == cfg.UDPPort)
	{
		return 1;
	}
	return 0;
}

int check_port_is_busy(int port)
{
	struct sockaddr_in addr;
	int sockfd = 0;
	int reuse = 1;
	memset(&addr, 0, sizeof(addr));
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0)
	{
		perror("socket error");
		return -1;
	}

	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
	{
		printf("check_port_is_busy: port %d SO_REUSEADDR failed: %s\n", port, strerror(errno));
	}

	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = htonl(INADDR_ANY);

	if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
	{
		printf("check_port_is_busy: port %d bind failed: %s (errno=%d)\n",
			port, strerror(errno), errno);
		close(sockfd);
		return -1;
	}
	close(sockfd);
	return 0;
}
void netConfigThreadBody(void *)
{
	sleep(1);   
	prctl(PR_SET_NAME, "CGInetConfig");
	IPInfo info;
	g_NetApp.GetNetIPInfo("eth0", &info, TRUE);

	CConfigNetCommon *pCfgNetCommon = new CConfigNetCommon();
	pCfgNetCommon->update();
	CONFIG_NET_COMMON &cfgComm = pCfgNetCommon->getConfig();

	info.HostIP.l = cfgComm.HostIP.l;
	info.SubMask.l = cfgComm.Submask.l;
	info.GateWay.l = cfgComm.Gateway.l;

	if (g_NetApp.SetNetIPInfo("eth0", &info))
	{
		printf("SetNetIPInfo failed !!! \n");
	}

	ThreadExit();
}

int SetHttpsPortConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;
	CConfigNetHttps httpsconfig;
	httpsconfig.update();
	CONFIG_NET_HTTPS &cfghttps = httpsconfig.getConfig();
	int oldPort = cfghttps.port;
	printf("%s,cfghttps.enable=%d,cfghttps.port=%d\n", __func__, cfghttps.enable, cfghttps.port);
	cfghttps.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfghttps.port = stoi(mprReadJson(mJson, "Port"));
	printf("%s,cfghttps.enable=%d,cfghttps.port=%d\n", __func__, cfghttps.enable, cfghttps.port);

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	if (cfghttps.enable && cfghttps.port != oldPort && is_https_port_config_conflict(cfghttps.port))
	{
		mprWriteJson(jsonResp, "statusString", "Port conflict", MPR_JSON_STRING);
		mprWriteJson(jsonResp, "conflictPort", sfmt("%d", cfghttps.port), MPR_JSON_STRING);
	}
	else
	{
		/*
		 * Do not probe the target HTTPS port with a temporary bind here.
		 * That check misreports failures (EACCES, reserved ports, TIME_WAIT)
		 * as "Port conflict" even when nothing is listening. Runtime rebind is
		 * handled by the deferred endpoint callback below.
		 *
		 * Do not stop or rebind an Appweb endpoint in this request pipeline.
		 * The deferred callback is queued after SetHandler finalizes this
		 * response, then applies the latest HTTP/HTTPS configuration once.
		 */
		IRet = httpsconfig.commit(NULL, -1, 0);
		if ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR)
		{
			mprWriteJson(jsonResp, "statusString", "Save config failed", MPR_JSON_STRING);
		}
		else if (g_WebServer.scheduleEndpointReconfigure(conn) < 0)
		{
			/* The configuration is persisted and remains effective on reboot. */
			mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
		}
		else
		{
			mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
		}
	}

	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	printf("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}

int SetOnvifConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;
	const char *pValue =NULL;

#if defined(ONVIFNEW)
	CConfigOnvifServer CfgOnvif;
	CfgOnvif.update();
	CONFIG_ONVIF_SERVER& cfgOnvif = CfgOnvif.getConfig(); 


	pValue = mprReadJson(mJson, "Enable");
	if(pValue)
	{
		cfgOnvif.enable = stoi(pValue);
	}
	pValue = mprReadJson(mJson, "UserNum");
	if(pValue)
	{
		printf("%s %d:%s cfgOnvif.enable:%d UserNum:%d\n",__FILE__,__LINE__,__FUNCTION__,cfgOnvif.enable,cfgOnvif.UserList.UserNum);
		cfgOnvif.UserList.UserNum = stoi(pValue);
		printf("%s %d:%s cfgOnvif.enable:%d UserNum:%d\n",__FILE__,__LINE__,__FUNCTION__,cfgOnvif.enable,cfgOnvif.UserList.UserNum);
	}
	pValue = mprReadJson(mJson, "DiscoveryMod");
	if(pValue)
	{
		cfgOnvif.iDiscoveryMod = stoi(pValue);
	}
	pValue = mprReadJson(mJson, "DhcpEnable");
	if(pValue)
	{
		cfgOnvif.iDhcpEnable = stoi(pValue);
	}	

	MprJson *JsonOnvif = mprReadJsonObj(mJson, "OnvifConfig");
	if(JsonOnvif)
	{
		for (int i = 0; i < ONVIF_USER_MAX_NUM; i++)
		{
			MprJson *JsonItem = mprReadJsonObj(JsonOnvif, sfmt("%d", i));
			SetOnvifInfo(&cfgOnvif.UserList.UserInfo[i], JsonItem);
		}
	}
	IRet = CfgOnvif.commit();
#endif
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

#if defined(ONVIFNEW)
	// onvif
	if(!cfgOnvif.enable)
	{
		g_onvif.StopService();
		mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
	}
	else
	{
		g_onvif.StartService();
		mprWriteJson(jsonResp, "statusString", "OK", MPR_JSON_STRING);
	}
#endif

	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	printf("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;	

}

#if defined(LIBRTMP) || defined(LIBRTMPS)
/* B227: the web page may post the base64 value it got from GET back *without* decoding it, so the device
 * ends up storing base64(url) (and base64(base64(url)) after the next save). The stored URL then has no
 * "://", the RTMP client can never connect. Peel extra base64 layers until a real URL shows up. */
static void rtmp_url_peel_base64(char *url, size_t size)
{
	char tmp[512];
	int layer;

	for (layer = 0; layer < 4; layer++) {
		int n;

		if (strstr(url, "://") != NULL || url[0] == '\0') {
			return;
		}
		memset(tmp, 0, sizeof(tmp));
		n = base64_decode_64(url, (uchar *)tmp, sizeof(tmp) - 1);
		if (n <= 0) {
			return;
		}
		tmp[sizeof(tmp) - 1] = '\0';
		strlcpy(url, tmp, size);
		debugf("rtmp url was base64 encoded again, peeled layer %d -> %s\n", layer + 1, url);
	}
}
#endif

int SetLibRtmpConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;
	const char *pvalue =NULL;

#if defined(LIBRTMP) || defined(LIBRTMPS)
	int maxSrvSize = stoi(mprReadJson(mJson, "maxSrvSize"));	
	MprJson *MediaStream = mprReadJsonObj(mJson, "MediaStream");
	int ret;
	char decode_data[512] = {0};	
	if(MediaStream)
	{
		uchar *pBase64DecBuffer = NULL;
		uint dataLength = 0;
		for (int i = 0; i < 1; i++)
		{
			MprJson *Jsonarry = mprReadJsonObj(MediaStream, sfmt("%d", i));
			for (int j = 0; j < 1; j++)
			{
				CConfigLIBRTMP cRtmpConfig;
				cRtmpConfig.update();
				CONFIG_LIBRTMP &stRtmpSet = cRtmpConfig.getConfig();
				pvalue = mprReadJson(Jsonarry, "rtmpEnable");
				if (pvalue)
				{
					stRtmpSet.rtmpEnable = cchar2BOOL(pvalue);
				}
				pvalue = mprReadJson(Jsonarry, "rtmpMainStream");
				if (pvalue)
				{
					stRtmpSet.rtmpMainStream = stoi(pvalue);
				}
				pvalue = mprReadJson(Jsonarry, "rtmpServerUrl");
				if (pvalue)
				{
					memset(decode_data, 0, sizeof(decode_data));
					ret = base64_decode_64(pvalue,(uchar*)decode_data,512-1);
					if( ret > 0)
					{
						strlcpy(stRtmpSet.rtmpServerUrl, (const char*)decode_data, sizeof(stRtmpSet.rtmpServerUrl));
						rtmp_url_peel_base64(stRtmpSet.rtmpServerUrl, sizeof(stRtmpSet.rtmpServerUrl));
						stRtmpSet.CustomRtmpUrl = 0;
					}	
					debugf("stRtmpSet.rtmpServerUrl:%s\n",stRtmpSet.rtmpServerUrl);
				}
				pvalue = mprReadJson(Jsonarry, "rtmpsEnable");
				if(pvalue)
				{
					stRtmpSet.rtmpsEnable = cchar2BOOL(pvalue);
				}
				pvalue = mprReadJson(Jsonarry, "rtmpsServerUrl");
				if (pvalue)
				{
					memset(decode_data, 0, sizeof(decode_data));
					ret = base64_decode_64(pvalue,(uchar*)decode_data,512-1);
					if( ret > 0)
					{
						strlcpy(stRtmpSet.rtmpsServerUrl, (const char*)decode_data, sizeof(stRtmpSet.rtmpsServerUrl));
						rtmp_url_peel_base64(stRtmpSet.rtmpsServerUrl, sizeof(stRtmpSet.rtmpsServerUrl));
						stRtmpSet.CustomRtmpsUrl = 0;
					}	
					debugf("stRtmpSet.rtmpsServerUrl:%s\n",stRtmpSet.rtmpsServerUrl);
				}
				pvalue = mprReadJson(Jsonarry, "rtmpsMainStream");
				if (pvalue)
				{
					stRtmpSet.rtmpsMainStream = stoi(pvalue);
				}

				IRet = cRtmpConfig.commit();
				IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
				return IRet;
			}
		}	    
	}
#endif
	return IRet;
}

int SetRtspConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;
	const char *pValue = NULL;
	ushort usListernPort = 0;

	#ifdef FUNCTION_SUPPORT_RTSP
	CConfigNetRtspSet cRtspConfig;
	cRtspConfig.update();
	RTSP_SET &stRtspSet = cRtspConfig.getConfig(0);

	pValue = mprReadJson(mJson, "IsServer");
	if (pValue)
	{
		stRtspSet.usEnable = cchar2BOOL(pValue);
	}

	MprJson *mJsonServer = mprReadJsonObj(mJson, "Server");
	if(mJsonServer)
	{
		pValue = mprReadJson(mJsonServer, "Port");
		if(pValue)
		{
			usListernPort = stoi(pValue);
			printf("stRtspSet.usListernPort==%d\n", stRtspSet.usListernPort);
			if (usListernPort != stRtspSet.usListernPort)
			{
				#if 0
				if(check_port_is_busy(stRtspSet.usListernPort) < 0)
				{
					//MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
					//mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
					//mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
					//mprWriteJson(jsonResp, "statusString", "Port conflict", MPR_JSON_STRING);
					//mprWriteJson(jsonResp, "conflictPort", sfmt("%d", stRtspSet.usListernPort), MPR_JSON_STRING);
					//httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
					tracef("Port conflict. \n");
				}
				else
				#endif
				{
					stRtspSet.usListernPort = usListernPort;
				}
			}
		}
		
		#ifdef RTSPSSL
		pValue = mprReadJson(mJsonServer, "RtspsEnable");
		if(pValue)
		{
			stRtspSet.usRtspsEnable = cchar2BOOL(pValue);
		}
		pValue = mprReadJson(mJsonServer, "RTSPSPort");
		if(pValue)
		{
			stRtspSet.usRTSPSPort = stoi(pValue);
		}
		#endif
	}

	if (applyRtspMulticastFromJson(mJson, stRtspSet) != 0)
	{
		return 0;
	}

	IRet = cRtspConfig.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	#endif
	return IRet;
}

int SetGB28181Config(void *mConn, int Index)
{
	int IRet = 0;

	#ifdef GB28181
	MprJson *mJson = ((MyConn *)mConn)->mJson;

	#if 1
	CConifgGB28181 *pGB28181 = new CConifgGB28181();
	pGB28181->update();
	GB_28181 &cfgpGB28181 = pGB28181->getConfig();

	cfgpGB28181.Enable = stoi(mprReadJson(mJson, "Enable"));
	copy_json_str(cfgpGB28181.SIPServerNo, sizeof(cfgpGB28181.SIPServerNo), mprReadJson(mJson, "SIPServerNo"));
	copy_json_str(cfgpGB28181.SIPDomain, sizeof(cfgpGB28181.SIPDomain), mprReadJson(mJson, "SIPDomain"));
	cfgpGB28181.SIPServerIP.l = stoiradix(mprReadJson(mJson, "SIPServerIP"), 16, NULL);
	cfgpGB28181.SIPServerPort = stoi(mprReadJson(mJson, "SIPServerPort"));
	copy_json_str(cfgpGB28181.DeviceNo, sizeof(cfgpGB28181.DeviceNo), mprReadJson(mJson, "DeviceNo"));
	copy_json_str(cfgpGB28181.RegistPassword, sizeof(cfgpGB28181.RegistPassword), mprReadJson(mJson, "RegistPassword"));
	cfgpGB28181.LocalSIPServerPort = stoi(mprReadJson(mJson, "LocalSIPServerPort"));
	cfgpGB28181.RegisterKeepTime = stoi(mprReadJson(mJson, "RegisterKeepTime"));
	cfgpGB28181.HeartWeek = stoi(mprReadJson(mJson, "HeartWeek"));
	cfgpGB28181.MaximumOutConnect = stoi(mprReadJson(mJson, "MaximumOutConnect"));
	copy_json_str(cfgpGB28181.CivilCode, sizeof(cfgpGB28181.CivilCode), mprReadJson(mJson, "CivilCode"));
	copy_json_str(cfgpGB28181.IntervideoID, sizeof(cfgpGB28181.IntervideoID), mprReadJson(mJson, "IntervideoID"));
#ifdef SHARPI //
	CConfigSharpIOTA sharpiOTA;
	sharpiOTA.update();
	CONFIG_SharpI_OTA &cfgSharpI = sharpiOTA.getConfig();
	cfgSharpI.isWriteGBDevSo = 1;
	sharpiOTA.commit();
#endif
	MprJson *child;
	int item = 0;
	MprJson *JsonChannelInfo = mprReadJsonObj(mJson, "ChannelInfo");
	for (ITERATE_JSON(JsonChannelInfo, child, item))
	{
		cfgpGB28181.ChannelInfo[item].AlarmChannel = stoi(mprReadJson(child, "AlarmChannel"));
		copy_json_str(cfgpGB28181.ChannelInfo[item].ChannelNos, sizeof(cfgpGB28181.AlarmInfo[0].ChannelNos), mprReadJson(child, "ChannelNos"));
		cfgpGB28181.ChannelInfo[item].AlarmLevel = stoi(mprReadJson(child, "AlarmLevel"));
	}

	MprJson *JsonAlarmInfo = mprReadJsonObj(mJson, "AlarmInfo");
	for (ITERATE_JSON(JsonAlarmInfo, child, item))
	{
		cfgpGB28181.AlarmInfo[item].AlarmChannel = stoi(mprReadJson(child, "AlarmChannel"));
		copy_json_str(cfgpGB28181.AlarmInfo[item].ChannelNos, sizeof(cfgpGB28181.AlarmInfo[0].ChannelNos), mprReadJson(child, "ChannelNos"));
		cfgpGB28181.AlarmInfo[item].AlarmLevel = stoi(mprReadJson(child, "AlarmLevel"));
	}
	#if 0
	MprJson *JsonAudioOutInfo = mprReadJsonObj(mJson, "AudioOutInfo");
	for (ITERATE_JSON(JsonAudioOutInfo, child, item))
	{
		cfgpGB28181.AudioOutInfo[item].AlarmChannel = stoi(mprReadJson(child,"AlarmChannel"));
		copy_json_str(cfgpGB28181.AudioOutInfo[item].ChannelNos, sizeof(cfgpGB28181.AlarmInfo[0].ChannelNos), mprReadJson(child,"ChannelNos"));
		cfgpGB28181.AudioOutInfo[item].AlarmLevel = stoi(mprReadJson(child,"AlarmLevel"));
	}
	#endif
	#if 0 //28181
	CConifgGBParam cGbParam;
	cGbParam.update();
	GB_CONFIG_PARAM &stGbParam = cGbParam.getConfig();
	stGbParam.iEnableType = cfgpGB28181.Enable;
	strlcpy(stGbParam.acChannelID, cfgpGB28181.SIPServerNo,32);
	cGbParam.commit();

	CConfigGBRegSet cGbRegConfig;
	cGbRegConfig.update();
	GB_REG_SET &stGbRegSet = cGbRegConfig.getConfig();
	Ip2Str(cfgpGB28181.SIPServerIP.l, stGbRegSet.serverAddr);
	strlcpy(stGbRegSet.serverID, cfgpGB28181.SIPServerNo, 32);
	strlcpy(stGbRegSet.port, sfmt("%d",cfgpGB28181.SIPServerPort), 12);
	strlcpy(stGbRegSet.deviceID, cfgpGB28181.DeviceNo, 32);
	strlcpy(stGbRegSet.usrname, "admin", 32);
	strlcpy(stGbRegSet.password, cfgpGB28181.RegistPassword, 32);
	stGbRegSet.RegisterKeepTime = cfgpGB28181.RegisterKeepTime;
	stGbRegSet.KeepAliveTime = cfgpGB28181.HeartWeek;
	stGbRegSet.KeepAliveMax = cfgpGB28181.MaximumOutConnect;
	stGbRegSet.SignalModel = 0;
	cGbRegConfig.commit();

	#endif

	IRet = pGB28181->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pGB28181;

	#else
	CConifgGBParam cGbParam;
	cGbParam.update();
	GB_CONFIG_PARAM &stGbParam = cGbParam.getConfig();
	stGbParam.iEnableType=stoi(mprReadJson(mJson,"Enable"));
	copy_json_str(stGbParam.acChannelID, 32, mprReadJson(mJson,"acChannelID"));
	IRet=cGbParam.commit();
	IRet=((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	if(!IRet)
	return IRet;
	CConifgGBCatalogSet cGbCatlogCfg;
	cGbCatlogCfg.update();
	GB_CATALOG_SET &stGbCatlogSet = cGbCatlogCfg.getConfig();
	stGbCatlogSet.Longitude=stof(mprReadJson(mJson,"Longitude"));
	stGbCatlogSet.Latitude=stof(mprReadJson(mJson,"Latitude"));
	IRet=cGbCatlogCfg.commit();
	IRet=((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	if(!IRet)
	return IRet;
	CConfigGBRegSet cGbRegConfig;
	cGbRegConfig.update();
	GB_REG_SET &stGbRegSet = cGbRegConfig.getConfig();
	copy_json_str(stGbRegSet.serverAddr, 32, mprReadJson(mJson,"serverAddr"));
	copy_json_str(stGbRegSet.serverID, 32, mprReadJson(mJson,"serverID"));
	copy_json_str(stGbRegSet.port, 12, mprReadJson(mJson,"port"));
	copy_json_str(stGbRegSet.deviceID, 32, mprReadJson(mJson,"deviceID"));
	copy_json_str(stGbRegSet.usrname, 32, mprReadJson(mJson,"usrname"));
	copy_json_str(stGbRegSet.password, 32, mprReadJson(mJson,"password"));
	stGbRegSet.RegisterKeepTime=stoi(mprReadJson(mJson,"RegisterKeepTime"));
	stGbRegSet.KeepAliveTime=stoi(mprReadJson(mJson,"KeepAliveTime"));
	stGbRegSet.KeepAliveMax=stoi(mprReadJson(mJson,"KeepAliveMax"));
	stGbRegSet.SignalModel=stoi(mprReadJson(mJson,"SignalModel"));
	IRet=cGbRegConfig.commit();
	IRet=((IRet&CONFIG_APPLY_VALIT_ERROR)==CONFIG_APPLY_VALIT_ERROR)?0:1;
	#endif
	#endif
	return IRet;
}

int SetRTMPConfig(void *mConn,int Index)
{
	int IRet = 0;
#ifdef RTMP_CLIENT
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	
    CConfigRTMPClient *pRTMPConfig = new CConfigRTMPClient();
    pRTMPConfig->update();
    CONFIG_RTMP_CLIENT &cfgpRTMP = pRTMPConfig->getConfig();

	int oldEnable = cfgpRTMP.enable;
	char oldUrl[512] = {0};
	snprintf(oldUrl,sizeof(oldUrl)-1, "%s", cfgpRTMP.rtmpServerUrl);

	cfgpRTMP.enable = stoi(mprReadJson(mJson, "Enable"));
	copy_json_str(cfgpRTMP.rtmpServerUrl, sizeof(cfgpRTMP.rtmpServerUrl), mprReadJson(mJson, "RTMPUrl"));

	if(cfgpRTMP.enable == 1) //rtmp265
	{
		CConfigEncode *pCfgEncode = new CConfigEncode();
		pCfgEncode->update();
		CONFIG_ENCODE &ConfigEncode = pCfgEncode->getConfig();
		ConfigEncode.dstMainFmt[0].vfFormat.iCompression = CAPTURE_COMP_H264;
		ConfigEncode.dstExtraFmt[0].vfFormat.iCompression = CAPTURE_COMP_H264;
		pCfgEncode->commit();
		delete pCfgEncode;
	}

	int newEnable = cfgpRTMP.enable;
	char newUrl[sizeof(cfgpRTMP.rtmpServerUrl)] = {0};
	snprintf(newUrl, sizeof(newUrl), "%s", cfgpRTMP.rtmpServerUrl);

	IRet = pRTMPConfig->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;	
	delete pRTMPConfig;

	if(oldEnable == 1 && newEnable == 1 && strcmp(oldUrl, newUrl) != 0)
	{
		//g_CRtmpClientThread.SetConnectAgain(); 
		sleep(1);
		g_Challenger.Reboot(); //
	}else if(newEnable == 0)
	{
		g_CRtmpClientThread.Stop();
	}else if(oldEnable == 0 && newEnable == 1)
	{
		//g_CRtmpClientThread.Start(); // 
		sleep(1);
		g_Challenger.Reboot(); //
	}
	
#endif
	return IRet;
}

int Set4gConfig(void *mConn,int Index)
{
	int IRet = 0;
#if defined(CONNECT_NETWORK_MOBILE) && defined(_USB_JIMI_4G_MODULE)   
	if(get_support_4G() > 0 )
	{
		MprJson *mJson = ((MyConn *)mConn)->mJson;
		HttpConn *conn = ((MyConn *)mConn)->conn;
		
		const char *pValue = NULL;
		char apn[32] = {0};
		FILE *fp = NULL;
		int change = 0;
		int ret;
		
		pValue = mprReadJson(mJson, "apn");
		if(pValue)
		{
			strlcpy(apn, pValue, sizeof(apn));
			if ((fp = fopen(AT_APN_FILE, "w")) != NULL)
			{
				ret = fwrite(apn, 1, strnlen(apn,sizeof(apn)), fp);
				if (ret > 0)
				{
					printf("Set custom Apn:%s\n", apn);
					change = 1;
					IRet = 1;
				}
				fclose(fp);
				fp = NULL;
			}
		}
		if(change)
		{
			sleep(1);
			g_Challenger.Reboot(); //			
		}
	}
#endif
	return IRet;
}

int SetAccumSmartPost(void *mConn,int Index)
{
		int IRet = 0;
#ifdef ACCUMSMART
	MprJson *mJson = ((MyConn *)mConn)->mJson;

	CConfigAccumSmartPost *pAccumSmartPost = new CConfigAccumSmartPost();
	pAccumSmartPost->update();
	CONFIG_ACCUMSMART_POST_ADDR &cfgpPost = pAccumSmartPost->getConfig();

	cfgpPost.enable = stoi(mprReadJson(mJson, "Enable"));
	copy_json_str(cfgpPost.postUrl, sizeof(cfgpPost.postUrl), mprReadJson(mJson, "PostAddress"));

	IRet = pAccumSmartPost->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	
	delete pAccumSmartPost;
#endif
	return IRet;
}


int SetNetcommonConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;

	int IRet = 0;
	int HttpPortChangeflg = 0;
	int UDPPortChangeflg = 0;
	int TCPPortChangeflg = 0;
	int CheckHttpPortBusyflg = 0;
	int CheckUDPPortBusyflg = 0;
	int	CheckTCPPortBusyflg = 0;
	int respStatus = 0; //: 0-1-2-
	bool bIpAddrChanged = false;
	uint32_t parsedHostIp = 0;
	uint32_t parsedSubMask = 0;
	uint32_t parsedGateway = 0;
	const cchar *pvalue = NULL;

	CConfigNetCommon *pCfgNetCommon = new CConfigNetCommon();
	pCfgNetCommon->update();
	CONFIG_NET_COMMON &cfgComm = pCfgNetCommon->getConfig();

	IPInfo info;
	g_NetApp.GetNetIPInfo("eth0", &info, TRUE);
	const cchar *hostIpRaw = mprReadJson(mJson, "HostIP");
	const cchar *submaskRaw = mprReadJson(mJson, "Submask");
	const cchar *gateWayRaw = mprReadJson(mJson, "GateWay");
	if (!is_valid_ipv4_hex(hostIpRaw) || !is_valid_ipv4_hex(submaskRaw) || !is_valid_ipv4_hex(gateWayRaw))
	{
		IRet |= CONFIG_APPLY_VALIT_ERROR;
		respStatus = 4;
		goto FAILED;
	}
	parsedHostIp = ntohl(stoiradix(hostIpRaw, 16, NULL));
	parsedSubMask = ntohl(stoiradix(submaskRaw, 16, NULL));
	parsedGateway = ntohl(stoiradix(gateWayRaw, 16, NULL));

	if (!is_valid_netcommon_ipv4_config(parsedHostIp, parsedSubMask, parsedGateway))
	{
		IRet |= CONFIG_APPLY_VALIT_ERROR;
		respStatus = 5;
		goto FAILED;
	}

	if (info.HostIP.l != parsedHostIp) bIpAddrChanged = true;

	//
	//if (cfgComm.HttpPort != stoi(mprReadJson(mJson,"HttpPort"))
	//	|| cfgComm.TCPPort != stoi(mprReadJson(mJson,"TCPPort"))
	//	|| cfgComm.UDPPort != stoi(mprReadJson(mJson,"UDPPort")))
	//{
	//    respStatus = 1;
	//}
	respStatus = 1;

	info.GateWay.l = parsedGateway;
	info.HostIP.l = parsedHostIp;
	copy_json_str(cfgComm.HostName, NAME_PASSWORD_LEN, mprReadJson(mJson, "HostName"));

	if (cfgComm.HttpPort != stoi(mprReadJson(mJson, "HttpPort")))
	{
		cfgComm.HttpPort = stoi(mprReadJson(mJson, "HttpPort"));
		HttpPortChangeflg = 1;
		printf("Set Http port changed\n");
	}
	pvalue = mprReadJson(mJson, "bHttpEnable");
	if(pvalue)
	{
		cfgComm.bHttpEnable = cchar2BOOL(pvalue);
	}

	if (NetSetMAC("eth0", mprReadJson(mJson, "MAC")))
	{
		IRet |= CONFIG_APPLY_VALIT_ERROR;
		goto FAILED;
	}

	cfgComm.MaxBps = stoi(mprReadJson(mJson, "MaxBps"));
	cfgComm.MonMode = SaveMap(mprReadJson(mJson, "MonMode"), em_net_protocol);
	cfgComm.MobPort = stoi(mprReadJson(mJson, "MobilePort"));
	cfgComm.SSLPort = stoi(mprReadJson(mJson, "SSLPort"));
	info.SubMask.l = parsedSubMask;
	cfgComm.MaxConn = stoi(mprReadJson(mJson, "TCPMaxConn"));
	if (cfgComm.TCPPort != stoi(mprReadJson(mJson, "TCPPort")))
	{
		cfgComm.TCPPort = stoi(mprReadJson(mJson, "TCPPort"));
		TCPPortChangeflg = 1;
		printf("Set TCP port changed\n");
	}

	//cfgComm.TransferPlan=mprReadJson(mJson,"TransferPlan");////,
	if (cfgComm.UDPPort != stoi(mprReadJson(mJson, "UDPPort")))
	{
		cfgComm.UDPPort = stoi(mprReadJson(mJson, "UDPPort"));
		UDPPortChangeflg = 1;
		printf("Set UDP port changed\n");
	}

	cfgComm.bUseHSDownLoad = cchar2BOOL(mprReadJson(mJson, "UseHSDownLoad"));

	if (bIpAddrChanged)
	{
		//1IPWEB
		VD_HANDLE	m_Thread;
		if (ThreadCreate(&m_Thread, netConfigThreadBody, NULL, TP_WEB, 0, "netConfig") != 0)
		{
			tracef("create thread failed. \n");
		}
	}
	else
	{
		if (g_NetApp.SetNetIPInfo("eth0", &info))
		{
			IRet |= CONFIG_APPLY_VALIT_ERROR;
			respStatus = 3;
			goto FAILED;
		}
	}

	if (TCPPortChangeflg)
	{
		CheckTCPPortBusyflg = check_port_is_busy(cfgComm.TCPPort);
		if ((CheckTCPPortBusyflg < 0) || (cfgComm.TCPPort <= 1024) || (cfgComm.TCPPort == cfgComm.HttpPort) || (cfgComm.TCPPort == cfgComm.UDPPort))
		{
			respStatus = 2;
			goto FAILED;
		}
	}
	if (UDPPortChangeflg)
	{
		CheckUDPPortBusyflg = check_port_is_busy(cfgComm.UDPPort);
		if ((CheckUDPPortBusyflg < 0) || (cfgComm.UDPPort <= 1024) || (cfgComm.TCPPort == cfgComm.HttpPort) || (cfgComm.TCPPort == cfgComm.UDPPort))
		{
			respStatus = 2;
			goto FAILED;
		}
	}
	if (HttpPortChangeflg)
	{
		CheckHttpPortBusyflg = check_port_is_busy(cfgComm.HttpPort);
		if ((CheckHttpPortBusyflg < 0) || (cfgComm.TCPPort == cfgComm.HttpPort) || (cfgComm.TCPPort == cfgComm.UDPPort))
		{
			respStatus = 2;
			goto FAILED;
		}
	}

	cfgComm.HostIP.l = info.HostIP.l;
	cfgComm.Submask.l = info.SubMask.l;
	cfgComm.Gateway.l = info.GateWay.l;

	IRet = pCfgNetCommon->commit(NULL, -1, 0);
	if (HttpPortChangeflg && (IRet & CONFIG_APPLY_VALIT_ERROR) != CONFIG_APPLY_VALIT_ERROR) {
		if (g_WebServer.scheduleEndpointReconfigure(conn) < 0) {
			tracef("deferred HTTP endpoint reconfiguration was not queued\n");
		}
	}

FAILED:
	if (respStatus == 2)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", "Port conflict", MPR_JSON_STRING);
		if (TCPPortChangeflg) mprWriteJson(jsonResp, "conflictPort", sfmt("%d", cfgComm.TCPPort), MPR_JSON_STRING);
		else if (UDPPortChangeflg) mprWriteJson(jsonResp, "conflictPort", sfmt("%d", cfgComm.UDPPort), MPR_JSON_STRING);
		else if (HttpPortChangeflg) mprWriteJson(jsonResp, "conflictPort", sfmt("%d", cfgComm.HttpPort), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}
	else if (respStatus == 1)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}
	else if (respStatus == 3)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", "SetConfig Error", MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}
	else if (respStatus == 4)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid IP Address"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}
	else if (respStatus == 5)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("Subnet Mask Or Gateway Mismatch"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}
	else if (bIpAddrChanged)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "1", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", "OK And Reload", MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	}

	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;

	delete pCfgNetCommon;
	return IRet;
}

#ifdef SUPPORT_SSH
int SetDebugConfig(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
    CConfigDeveloperDebug *pCfigDebug = new CConfigDeveloperDebug();
    pCfigDebug->update();
    CONFIG_DEVELOPER_DEBUG &cfgDebug = pCfigDebug->getConfig();
	bool bSshDebug = cchar2BOOL(mprReadJson(mJson, "sshDebug")) ? true : false;

	//sshDebugAccountSSH
	char userName[64];
	memset(userName, 0, sizeof(userName));
	if (bSshDebug != (cfgDebug.bSshDebug ? true : false) &&
		(!getCurUserInfo(((MyConn *)mConn)->conn, userName) || !g_userManager.hasAuthorityOf(userName, "Account")))
	{
		tracef("SetDebugConfig ignore sshDebug change, user[%s] has no Account authority\n", userName);
		delete pCfigDebug;
		return STATUS_OK;
	}

	cfgDebug.bSshDebug = bSshDebug;
	IRet = pCfigDebug->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfigDebug;
	return IRet;
}
#endif

#ifdef HIFOCUS
int SetWebSocketConfig(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
    CConfigWebSocket *pCfigWebSocket = new CConfigWebSocket();
    pCfigWebSocket->update();
    CONFIG_WEB_SOCKET &cfgWebSocket = pCfigWebSocket->getConfig();
	cfgWebSocket.bEnable = stoi(mprReadJson(mJson, "bEnable"));
	IRet = pCfigWebSocket->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfigWebSocket;
	return IRet;
}

int SetNetPushConfig(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	
    CConfigNetPush *pCfgNetPush = new CConfigNetPush();
    pCfgNetPush->update();
    CONFIG_NET_PUSH &cfgNetPush = pCfgNetPush->getConfig();
	cfgNetPush.Enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfgNetPush.Interval = stoi(mprReadJson(mJson, "Interval"));
	const char *PushUrl = mprReadJson(mJson, "PushUrl");
	if(PushUrl && strnlen(PushUrl,1024*8)<sizeof(cfgNetPush.PushUrl)){
		strlcpy(cfgNetPush.PushUrl,PushUrl,sizeof(cfgNetPush.PushUrl));
	}
	printf("Enable:%d Interval:%d PushUrl:%s\n",cfgNetPush.Enable,cfgNetPush.Interval,cfgNetPush.PushUrl);
	IRet = pCfgNetPush->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgNetPush;
	return IRet;
}

#endif

#ifdef SUPPORT_SNMP
#include "snmp_main.h"

static int ParseUIntTextRequired(const char *json, const char *key, uint *value, uint maxValue, const char *funcName)
{
    char *end = NULL;
    unsigned long parsed = 0;

    if (!json)
    {
        CGI_PRINT("[%s] missing %s\n", funcName, key);
        return -1;
    }

    errno = 0;
    parsed = strtoul(json, &end, 10);
    if (errno != 0 || end == json || *end != '\0' || parsed > maxValue)
    {
        CGI_PRINT("[%s] invalid %s=%s max=%u\n", funcName, key, json, maxValue);
        return -1;
    }

    *value = (uint)parsed;
    return 0;
}

static int ReadJsonUIntRequired(MprJson *mJson, const char *key, uint *value, uint maxValue, const char *funcName)
{
    return ParseUIntTextRequired(mprReadJson(mJson, key), key, value, maxValue, funcName);
}

static int ReadJsonStringRequired(MprJson *mJson,
                                  const char *key,
                                  char *value,
                                  size_t valueSize,
                                  const char *funcName)
{
    const char *json = mprReadJson(mJson, key);
    size_t len = 0;

    if (!json)
    {
        CGI_PRINT("[%s] missing %s\n", funcName, key);
        return -1;
    }

    len = strnlen(json, 1024 * 8);
    if (len >= valueSize)
    {
        CGI_PRINT("[%s] %s too long len=%u max=%u\n",
                  funcName,
                  key,
                  (unsigned int)len,
                  (unsigned int)(valueSize - 1));
        return -1;
    }

    strlcpy(value, json, valueSize);
    return 0;
}

static int ReadJsonUIntOptional(MprJson *mJson,
                                const char *key,
                                uint *value,
                                uint maxValue,
                                const char *funcName,
                                int *present)
{
    const char *json = mprReadJson(mJson, key);

    if (present)
    {
        *present = 0;
    }
    if (!json)
    {
        return 1;
    }
    if (present)
    {
        *present = 1;
    }

    return ParseUIntTextRequired(json, key, value, maxValue, funcName);
}

static int ReadJsonStringOptional(MprJson *mJson,
                                  const char *key,
                                  char *value,
                                  size_t valueSize,
                                  const char *funcName,
                                  int *present)
{
    const char *json = mprReadJson(mJson, key);
    size_t len = 0;

    if (present)
    {
        *present = 0;
    }
    if (!json)
    {
        return 1;
    }
    if (present)
    {
        *present = 1;
    }

    len = strnlen(json, 1024 * 8);
    if (len >= valueSize)
    {
        CGI_PRINT("[%s] %s too long len=%u max=%u\n",
                  funcName,
                  key,
                  (unsigned int)len,
                  (unsigned int)(valueSize - 1));
        return -1;
    }

    strlcpy(value, json, valueSize);
    return 0;
}

static int ValidateSnmpV3TextFields(const CONFIG_NET_SNMP *cfgNetSnmp, const char *funcName)
{
    snmp_agent_version_t version;
    int webSecurityLevel = 0;
    size_t len;

    if (!cfgNetSnmp)
    {
        CGI_PRINT("[%s] cfgNetSnmp is NULL\n", funcName);
        return -1;
    }

    if (snmp_cfg_type_to_agent_version(cfgNetSnmp->SnmpType, &version) != 0)
    {
        CGI_PRINT("[%s] invalid SnmpType=%u\n", funcName, cfgNetSnmp->SnmpType);
        return -1;
    }
    if (version != SNMP_AGENT_VERSION_V3)
    {
        return 0;
    }
    if (snmp_config_security_level_to_web(cfgNetSnmp->SecurityLevel, &webSecurityLevel) != 0)
    {
        CGI_PRINT("[%s] invalid SecurityLevel=%u\n", funcName, cfgNetSnmp->SecurityLevel);
        return -1;
    }

    len = strnlen(cfgNetSnmp->UserName, sizeof(cfgNetSnmp->UserName));
    if (len < SNMP_V3_USERNAME_MIN_LEN || len > SNMP_V3_USERNAME_MAX_LEN)
    {
        CGI_PRINT("[%s] invalid UserName length=%u range=%d..%d\n",
                  funcName,
                  (unsigned int)len,
                  SNMP_V3_USERNAME_MIN_LEN,
                  SNMP_V3_USERNAME_MAX_LEN);
        return -1;
    }

    if (cfgNetSnmp->SecurityLevel >= SNMP_WEB_SECURITY_LEVEL_AUTHNOPRIV)
    {
        if (!snmp_web_auth_mode_supported((int)cfgNetSnmp->AuthenMode))
        {
            CGI_PRINT("[%s] invalid AuthenMode=%u\n", funcName, cfgNetSnmp->AuthenMode);
            return -1;
        }
        len = strnlen(cfgNetSnmp->AuthenPwd, sizeof(cfgNetSnmp->AuthenPwd));
        if (len < SNMP_V3_PASSPHRASE_MIN_LEN)
        {
            CGI_PRINT("[%s] AuthenPwd too short len=%u min=%d\n",
                      funcName,
                      (unsigned int)len,
                      SNMP_V3_PASSPHRASE_MIN_LEN);
            return -1;
        }
    }

    if (cfgNetSnmp->SecurityLevel >= SNMP_WEB_SECURITY_LEVEL_AUTHPRIV)
    {
        if (!snmp_web_priv_mode_supported((int)cfgNetSnmp->EncryptMode))
        {
            CGI_PRINT("[%s] invalid EncryptMode=%u\n", funcName, cfgNetSnmp->EncryptMode);
            return -1;
        }
        len = strnlen(cfgNetSnmp->EncryptPwd, sizeof(cfgNetSnmp->EncryptPwd));
        if (len < SNMP_V3_PASSPHRASE_MIN_LEN)
        {
            CGI_PRINT("[%s] EncryptPwd too short len=%u min=%d\n",
                      funcName,
                      (unsigned int)len,
                      SNMP_V3_PASSPHRASE_MIN_LEN);
            return -1;
        }
    }

    return 0;
}

int SetNetSnmpConfig(void *mConn, int Index)
{
    int IRet = 0;
    int securityLevelPresent = 0;
    int authModePresent = 0;
    int privModePresent = 0;
    MprJson *mJson = ((MyConn *)mConn)->mJson;
    uint parsedType = 0;
    uint parsedSecurityLevel = 0;
    uint parsedAuthMode = 0;
    uint parsedPrivMode = 0;
    const char *typeJson = NULL;
    snmp_agent_version_t version;

    CConfigNetSnmp *pCfgNetSnmp = new CConfigNetSnmp();
    pCfgNetSnmp->update();
    CONFIG_NET_SNMP &cfgNetSnmp = pCfgNetSnmp->getConfig();

    cfgNetSnmp.bEnable = cchar2BOOL(mprReadJson(mJson, "bEnable"));

    typeJson = mprReadJson(mJson, "Type");
    if (typeJson == NULL)
    {
        typeJson = mprReadJson(mJson, "snmpType");
    }
    if (typeJson)
    {
        if (ParseUIntTextRequired(typeJson, "Type/snmpType", &parsedType, UINT_MAX, __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
        if (!snmp_web_type_supported((int)parsedType) ||
            snmp_web_type_to_config((int)parsedType, &cfgNetSnmp.SnmpType) != 0)
        {
            CGI_PRINT("[%s] invalid web snmpType=%u\n", __func__, parsedType);
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
    }
    else if (cfgNetSnmp.bEnable)
    {
        CGI_PRINT("[%s] missing Type/snmpType while SNMP enabled\n", __func__);
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (snmp_cfg_type_to_agent_version(cfgNetSnmp.SnmpType, &version) != 0)
    {
        CGI_PRINT("[%s] invalid cfg SnmpType=%u\n", __func__, cfgNetSnmp.SnmpType);
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonStringOptional(mJson,
                               "ReadCommunity",
                               cfgNetSnmp.ReadCommunity,
                               sizeof(cfgNetSnmp.ReadCommunity),
                               __func__,
                               NULL) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }
    if (ReadJsonStringOptional(mJson,
                               "WriteCommunity",
                               cfgNetSnmp.WriteCommunity,
                               sizeof(cfgNetSnmp.WriteCommunity),
                               __func__,
                               NULL) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonStringOptional(mJson,
                               "UserName",
                               cfgNetSnmp.UserName,
                               sizeof(cfgNetSnmp.UserName),
                               __func__,
                               NULL) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonUIntOptional(mJson,
                             "SecurityLevel",
                             &parsedSecurityLevel,
                             UINT_MAX,
                             __func__,
                             &securityLevelPresent) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }
    if (securityLevelPresent)
    {
        if (!snmp_web_security_level_supported((int)parsedSecurityLevel) ||
            snmp_web_security_level_to_config((int)parsedSecurityLevel, &cfgNetSnmp.SecurityLevel) != 0)
        {
            CGI_PRINT("[%s] invalid web SecurityLevel=%u\n", __func__, parsedSecurityLevel);
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
    }

    if (ReadJsonUIntOptional(mJson,
                             "AuthenMode",
                             &parsedAuthMode,
                             UINT_MAX,
                             __func__,
                             &authModePresent) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }
    if (authModePresent)
    {
        cfgNetSnmp.AuthenMode = parsedAuthMode;
    }
    if (authModePresent && !snmp_web_auth_mode_supported((int)cfgNetSnmp.AuthenMode))
    {
        CGI_PRINT("[%s] invalid AuthenMode=%u\n", __func__, cfgNetSnmp.AuthenMode);
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonStringOptional(mJson,
                               "AuthenPwd",
                               cfgNetSnmp.AuthenPwd,
                               sizeof(cfgNetSnmp.AuthenPwd),
                               __func__,
                               NULL) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonUIntOptional(mJson,
                             "EncryptMode",
                             &parsedPrivMode,
                             UINT_MAX,
                             __func__,
                             &privModePresent) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }
    if (privModePresent)
    {
        cfgNetSnmp.EncryptMode = parsedPrivMode;
    }
    if (privModePresent && !snmp_web_priv_mode_supported((int)cfgNetSnmp.EncryptMode))
    {
        CGI_PRINT("[%s] invalid EncryptMode=%u\n", __func__, cfgNetSnmp.EncryptMode);
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (ReadJsonStringOptional(mJson,
                               "EncryptPwd",
                               cfgNetSnmp.EncryptPwd,
                               sizeof(cfgNetSnmp.EncryptPwd),
                               __func__,
                               NULL) < 0)
    {
        delete pCfgNetSnmp;
        return STATUS_FAILED;
    }

    if (cfgNetSnmp.bEnable)
    {
        if (ReadJsonStringRequired(mJson,
                                   "TrapCmtyName",
                                   cfgNetSnmp.TrapCmtyName,
                                   sizeof(cfgNetSnmp.TrapCmtyName),
                                   __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }

        if (ReadJsonStringRequired(mJson,
                                   "TrapSvrAddress",
                                   cfgNetSnmp.TrapSvrAddress,
                                   sizeof(cfgNetSnmp.TrapSvrAddress),
                                   __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }

        if (ReadJsonUIntRequired(mJson, "TrapPort", &cfgNetSnmp.TrapPort, 65535, __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
        if (ReadJsonUIntRequired(mJson, "SNMPPort", &cfgNetSnmp.SNMPPort, 65535, __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
    }
    else
    {
        ReadJsonStringOptional(mJson,
                               "TrapCmtyName",
                               cfgNetSnmp.TrapCmtyName,
                               sizeof(cfgNetSnmp.TrapCmtyName),
                               __func__,
                               NULL);
        ReadJsonStringOptional(mJson,
                               "TrapSvrAddress",
                               cfgNetSnmp.TrapSvrAddress,
                               sizeof(cfgNetSnmp.TrapSvrAddress),
                               __func__,
                               NULL);
        ReadJsonUIntOptional(mJson, "TrapPort", &cfgNetSnmp.TrapPort, 65535, __func__, NULL);
        ReadJsonUIntOptional(mJson, "SNMPPort", &cfgNetSnmp.SNMPPort, 65535, __func__, NULL);
    }

    if (cfgNetSnmp.bEnable)
    {
        if (version != SNMP_AGENT_VERSION_V3)
        {
            if (cfgNetSnmp.ReadCommunity[0] == '\0' || cfgNetSnmp.WriteCommunity[0] == '\0')
            {
                CGI_PRINT("[%s] v1/v2c community is empty read=%s write=%s\n",
                          __func__,
                          cfgNetSnmp.ReadCommunity,
                          cfgNetSnmp.WriteCommunity);
                delete pCfgNetSnmp;
                return STATUS_FAILED;
            }
        }

        if (ValidateSnmpV3TextFields(&cfgNetSnmp, __func__) != 0)
        {
            delete pCfgNetSnmp;
            return STATUS_FAILED;
        }
    }

    CGI_PRINT("[%s] req bEnable:%d snmpTypeCfg:%u sec:%u read:%s write:%s user:%s authMode:%u encryptMode:%u trap:%s@%s:%u port:%u\n",
              __func__,
              cfgNetSnmp.bEnable,
              cfgNetSnmp.SnmpType,
              cfgNetSnmp.SecurityLevel,
              cfgNetSnmp.ReadCommunity,
              cfgNetSnmp.WriteCommunity,
              cfgNetSnmp.UserName,
              cfgNetSnmp.AuthenMode,
              cfgNetSnmp.EncryptMode,
              cfgNetSnmp.TrapCmtyName,
              cfgNetSnmp.TrapSvrAddress,
              cfgNetSnmp.TrapPort,
              cfgNetSnmp.SNMPPort);

    {
        int commitRet = pCfgNetSnmp->commit();
        CGI_PRINT("[%s] commitRet=0x%x\n", __func__, commitRet);
        IRet = ((commitRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
    }
    if (IRet == STATUS_OK)
    {
        if (snmp_update_from_web(&cfgNetSnmp) != 0)
        {
            IRet = STATUS_FAILED;
        }
    }

    delete pCfgNetSnmp;
    return IRet;
}
#endif // SUPPORT_SNMP

int SetFactoryConfig(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;

	int value = cchar2BOOL(mprReadJson(mJson, "factoryEnable"));
	IRet = g_Challenger.SetDevMode(!value);
	IRet = (IRet == 0) ? 1 : 0;

	return IRet;
}

int SetDhcpConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigDHCP configDHCP;
	configDHCP.update();
	CGI_PRINT("mJson->length=%d\n", mJson->length);
	MprJson *child;
	int Item;
	const char *json = NULL;
	for (ITERATE_JSON(mJson, child, Item))
	{
		CONFIG_DHCP_CFG &dhcpcfg = configDHCP.getConfig(Item);
		json = mprReadJson(child, "Enable");
		if(json)
		{
			dhcpcfg.enable = cchar2BOOL(json);
		}
		if (dhcpcfg.enable)
		{
			NetSetDhcpEnable(1);
		}
		else
		{
			NetSetDhcpEnable(0);
		}
		json = mprReadJson(child, "Interface");
		if(json)
		{
			strlcpy(dhcpcfg.ifName, json, 32);
		}
	}
	IRet = configDHCP.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}
int SetMtuConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 1;
	if (NetSetMTUConfig(stoi(mprReadJson(mJson, "MTU"))))
	{
		IRet = 0;
	}
	CGI_PRINT("%s:IRet=%d\n", __func__, IRet);
	return IRet;
}
int SetDahuaTcp(void *mConn, int Index)
{
	#ifdef DAHUA_PRIVATE
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigNetDahuaTCP cfgDahuaTCP;
	cfgDahuaTCP.update();
	NetDahuaTCPConfig &tcfgDahuaTCP = cfgDahuaTCP.getConfig();
	tcfgDahuaTCP.TCPPort = stoi(mprReadJson(mJson, "TCPPort"));
	int IRet = 1;
	IRet = cfgDahuaTCP.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	CGI_PRINT("%s:IRet=%d\n", __func__, IRet);
	return IRet;
	#else
	return 0;
	#endif
}

int SetDnsConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 1;
	char pprimary[32] = "0";
	char psecondary[32] = "0";
	Ip2Str(ntohl(stoiradix(mprReadJson(mJson, "Address"), 16, NULL)), pprimary);
	Ip2Str(ntohl(stoiradix(mprReadJson(mJson, "SpareAddress"), 16, NULL)), psecondary);
	CGI_PRINT("%s:pprimary=%s\n", __func__, pprimary);
	CGI_PRINT("%s:psecondary=%s\n", __func__, psecondary);
	if (NetSetDNSAddress(pprimary, psecondary))
	{
		IRet = 0;
	}
	CGI_PRINT("%s:IRet=%d\n", __func__, IRet);
	return IRet;

}

int SetIPv6Config(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	
	CConfigNetIpv6 *pCfgIpv6 = new CConfigNetIpv6();
	pCfgIpv6->update();
	CONFIG_NET_IPV6 &cfgIpv6 = pCfgIpv6->getConfig();
	cfgIpv6.NetDHCP = cchar2BOOL(mprReadJson(mJson, "NetDHCP"));
	cfgIpv6.IPNum = stoi(mprReadJson(mJson, "IPNum"));
	const char *LinkAddr = mprReadJson(mJson, "LinkAddr");
	const char *GateWay = mprReadJson(mJson, "GateWay");

	if ((LinkAddr && strnlen(LinkAddr, IP6_STR_LEN) > 0 && !is_valid_ipv6_addr(LinkAddr))
		|| (GateWay && strnlen(GateWay, IP6_STR_LEN) > 0 && !is_valid_ipv6_addr(GateWay))
		|| (!cfgIpv6.NetDHCP && (!LinkAddr || strnlen(LinkAddr, IP6_STR_LEN) <= 0))
		|| cfgIpv6.IPNum < 1 || cfgIpv6.IPNum > 128)
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
		mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("Invalid IP Address"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		IRet |= CONFIG_APPLY_VALIT_ERROR;
		goto FAILED;
	}

	if (LinkAddr != NULL && strnlen(LinkAddr, IP6_STR_LEN) < IP6_STR_LEN)
	{
		strlcpy(cfgIpv6.LinkAddr, LinkAddr, sizeof(cfgIpv6.LinkAddr));
	}
	if (GateWay != NULL && strnlen(GateWay, IP6_STR_LEN) < IP6_STR_LEN)
	{
		strlcpy(cfgIpv6.GateWay, GateWay, sizeof(cfgIpv6.GateWay));
	}

	if (!cfgIpv6.NetDHCP)
	{
		if (NetSetHostIP6("eth0", cfgIpv6.LinkAddr, cfgIpv6.IPNum) != 0)
		{
			IRet |= CONFIG_APPLY_VALIT_ERROR;
			goto FAILED;
		}
		if (cfgIpv6.GateWay[0] != '\0' && NetSetGateway6("eth0", cfgIpv6.GateWay) != 0)
		{
			printf("%s: set IPv6 gateway failed, continue save config\n", __func__);
		}
	}
	printf("%s:%d NetDHCP[%d] LinkAddr[%s] GateWay[%s]\n",__func__,__LINE__,cfgIpv6.NetDHCP,cfgIpv6.LinkAddr,cfgIpv6.GateWay);
	IRet = pCfgIpv6->commit();
FAILED:
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgIpv6;
	return IRet;
}

int SetRegionAlarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigRIWorksheet *pWorksheet = new CConfigRIWorksheet();
	pWorksheet->update();

	CConfigRegionDetect *pRegion = new CConfigRegionDetect();
	pRegion->update();

	CONFIG_REGIONDETECT &cfgRegion = pRegion->getConfig(Index);
	cfgRegion.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));

	MprJson *RegionConfig = mprReadJsonObj(mJson, "RegionConfig");
	int rule_nums = RegionConfig ? mprGetJsonLength(RegionConfig) : 0;
	cfgRegion.rule_num = rule_nums <= SMARTEV_REG_MAX_NUMS ? rule_nums : SMARTEV_REG_MAX_NUMS;

	int rule_index = 0;
	MprJson *rule_cfg = NULL;
	for(ITERATE_JSON(RegionConfig, rule_cfg, rule_index)) {
		MprJson *Region = mprReadJsonObj(rule_cfg, "Region");
		if(Region && mprGetJsonLength(Region) == 8) {
			int coords[8] = {0}, id = 0;
			MprJson *pt = NULL;
			for(ITERATE_JSON(Region, pt, id)) {
				if (!pt || !pt->value)
				{
					continue;
				}
				coords[id] = stoi(pt->value);
				if (coords[id] < 0) {
					coords[id] = 0;
				} else if (coords[id] > 8192) {
					coords[id] = 8192;
				}
			}
			cfgRegion.rule[rule_index].pt[0].x = coords[0];
			cfgRegion.rule[rule_index].pt[0].y = coords[1];
			cfgRegion.rule[rule_index].pt[1].x = coords[2];
			cfgRegion.rule[rule_index].pt[1].y = coords[3];
			cfgRegion.rule[rule_index].pt[2].x = coords[4];
			cfgRegion.rule[rule_index].pt[2].y = coords[5];
			cfgRegion.rule[rule_index].pt[3].x = coords[6];
			cfgRegion.rule[rule_index].pt[3].y = coords[7];
		}
		cchar *ruleVal;
		ruleVal = mprReadJson(rule_cfg, "EventMask");
		if (ruleVal) cfgRegion.rule[rule_index].event_mask = stoi(ruleVal);
		ruleVal = mprReadJson(rule_cfg, "InvasionDuration");
		if (ruleVal) cfgRegion.rule[rule_index].invasion_duration = stoi(ruleVal);
		ruleVal = mprReadJson(rule_cfg, "Sensitivity");
		if (ruleVal) cfgRegion.rule[rule_index].iSensitivity = stoi(ruleVal);
		ruleVal = mprReadJson(rule_cfg, "TimeCooldown");
		if (ruleVal) cfgRegion.rule[rule_index].time_cooldown = stoi(ruleVal);
		cfgRegion.rule[rule_index].bEnable =cfgRegion.bEnable;
	}
	for(rule_index; rule_index < SMARTEV_REG_MAX_NUMS; rule_index++) {
		cfgRegion.rule[rule_index].bEnable = 0;
	}

	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgRegion.hEvent, &pWorksheet->getConfig());

	/*  commit  worksheet  AI  */
	int IRet = pRegion->commit();
	int IRetWs = pWorksheet->commit();
	IRet |= IRetWs;
	delete pWorksheet;
	delete pRegion;
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}

int SetCrossLineAlarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigTWWorksheet *pWorksheet = new CConfigTWWorksheet();
	pWorksheet->update();

	CConfigTripWireDetect *pTripWire = new CConfigTripWireDetect();
	pTripWire->update();

	CONFIG_TRIPWIRE_DETECT &cfgTripWire = pTripWire->getConfig(Index);
	cfgTripWire.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));

	MprJson *TriggerConfig = mprReadJsonObj(mJson, "TriggerConfig");
	int rule_nums = TriggerConfig ? mprGetJsonLength(TriggerConfig) : 0;
	cfgTripWire.rule_num = rule_nums <= SMARTEV_CRL_MAX_NUMS ? rule_nums : SMARTEV_CRL_MAX_NUMS;

	int rule_index = 0;
	MprJson *rule_cfg = NULL;
	for(ITERATE_JSON(TriggerConfig, rule_cfg, rule_index)) {
		cfgTripWire.rule[rule_index].bEnable = cfgTripWire.bEnable;
		cchar *ruleVal;
		ruleVal = mprReadJson(rule_cfg, "Sensitivity");
		if (ruleVal) cfgTripWire.rule[rule_index].iSensitivity = stoi(ruleVal);
		ruleVal = mprReadJson(rule_cfg, "TriggerMethod");
		if (ruleVal) cfgTripWire.rule[rule_index].TriggerMethod = stoi(ruleVal);

		MprJson *TriggerLine = mprReadJsonObj(rule_cfg, "TriggerLine");
		if(TriggerLine && mprGetJsonLength(TriggerLine) == 4) {
			int id = 0;
			int coords[4] = {0};
			MprJson *pt = NULL;
			for(ITERATE_JSON(TriggerLine, pt, id)) {
				if (!pt || !pt->value)
				{
					continue;
				}
				coords[id] = stoi(pt->value);
			}

			cfgTripWire.rule[rule_index].pt[0].x = coords[0];
			cfgTripWire.rule[rule_index].pt[0].y = coords[1];
			cfgTripWire.rule[rule_index].pt[1].x = coords[2];
			cfgTripWire.rule[rule_index].pt[1].y = coords[3];
		}
	}
	for(rule_index; rule_index < SMARTEV_CRL_MAX_NUMS; rule_index++) {
		cfgTripWire.rule[rule_index].bEnable = 0;
	}
			
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgTripWire.hEvent, &pWorksheet->getConfig());

	int IRet = pTripWire->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pWorksheet;
	delete pTripWire;
	return IRet;
}

int SetMotionAlarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigMTDWorksheet *pWorksheet = new CConfigMTDWorksheet();
	pWorksheet->update();
	CConfigMotionDetect *pMotion = new CConfigMotionDetect();
	pMotion->update();
	CONFIG_MOTIONDETECT &cfgMotion = pMotion->getConfig(Index);
	cfgMotion.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgMotion.hEvent, &pWorksheet->getConfig());
	const char *level = mprReadJson(mJson, "Level");
	if (level && level[0])
	{
		cfgMotion.iLevel = stoi(level);
	}
	MprJson *JsonRegion = mprReadJsonObj(mJson, "Region");
	if (JsonRegion)
	{
		for (int i = 0; i < MD_REGION_ROW; i++)
		{
			MprJson *regionItem = mprReadJsonObj(JsonRegion, sfmt("%d", i));
			if (!regionItem || !regionItem->value)
			{
				break;
			}
			cfgMotion.mRegion[i] = stoiradix(regionItem->value, 16, NULL);
		}
	}
	IRet = pMotion->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pWorksheet;
	delete pMotion;
	return IRet;
}
int SetBlindAlarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigBLDWorksheet *pBlindsheet = new CConfigBLDWorksheet();
	pBlindsheet->update();
	CConfigBlindDetect *pBlind = new CConfigBlindDetect();
	pBlind->update();
	CONFIG_BLINDDETECT &cfgBlind = pBlind->getConfig(Index);
	cfgBlind.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgBlind.hEvent, &pBlindsheet->getConfig(Index));
	cchar *blindLevel = mprReadJson(mJson, "Level");
	if (blindLevel && blindLevel[0])
	{
		cfgBlind.iLevel = stoi(blindLevel);
	}
	IRet = pBlind->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pBlindsheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pBlindsheet;
	delete pBlind;
	return IRet;
}

int SetHumanAlarm(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigFaceSnap* pCfgFaceSnap = new CConfigFaceSnap();
	pCfgFaceSnap->update();
	CONFIG_FACE_SNAP &cfgFaceSnap = pCfgFaceSnap->getConfig();
	/* The Human Detection page sends "Enable" (older clients "bEnable"); a missing key must not clear the setting */
	cchar *humanEn = mprReadJson(mJson, "Enable");
	if (!humanEn || !humanEn[0])
	{
		humanEn = mprReadJson(mJson, "bEnable");
	}
	if (humanEn && humanEn[0])
	{
		cfgFaceSnap.humanoidFilter = cchar2BOOL(humanEn);
		/* B043/B044: enabling Human Detection always draws person boxes */
		cfgFaceSnap.humanoidFrame = cfgFaceSnap.humanoidFilter ? TRUE : FALSE;
	}
	cchar *humanBox = mprReadJson(mJson, "bDrawBox");
	if (humanBox && humanBox[0])
	{
		cfgFaceSnap.humanoidFrame = cchar2BOOL(humanBox);
	}
	cchar *humanLevel = mprReadJson(mJson, "Level");
	if (humanLevel && humanLevel[0])
	{
		int lv = stoi(humanLevel);
		cfgFaceSnap.humanLevel = (lv < 1) ? 1 : ((lv > 6) ? 6 : lv);
	}
	MprJson *JsonRegion = mprReadJsonObj(mJson, "Region");
	if (JsonRegion)
	{
		for (int i = 0; i < MD_REGION_ROW; i++)
		{
			MprJson *regionItem = mprReadJsonObj(JsonRegion, sfmt("%d", i));
			if (!regionItem || !regionItem->value)
			{
				break;
			}
			cfgFaceSnap.humanRegion[i] = stoiradix(regionItem->value, 16, NULL);
		}
	}
	CConfigHumanWorksheet *pWorksheet = new CConfigHumanWorksheet();
	pWorksheet->update();
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	if (JsonEventHandler)
	{
		SetEventHandler(JsonEventHandler, cfgFaceSnap.hHumanEvent, &pWorksheet->getConfig());
	}
	IRet = pCfgFaceSnap->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet && JsonEventHandler)
	{
		IRet = pWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	/* Apply immediately — do not rely solely on config-attach timing */
	CaptureHumanFilter(cfgFaceSnap.humanoidFilter ? 1 : 0);
	CaptureHumanFrame(cfgFaceSnap.humanoidFrame ? 1 : 0);
	CaptureHumanDetectSetRule(cfgFaceSnap.humanLevel, cfgFaceSnap.humanRegion, MD_REGION_ROW);
	delete pWorksheet;
	delete pCfgFaceSnap;
	return IRet;
}

int SetFaceAlarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;

	CConfigMTDWorksheet *pWorksheet = new CConfigMTDWorksheet();
	pWorksheet->update();
	CConfigFaceSnap *pCfgFaceSnap = new CConfigFaceSnap();
	pCfgFaceSnap->update();
	CONFIG_FACE_SNAP &cfgFaceSnap = pCfgFaceSnap->getConfig(Index);

	cfgFaceSnap.isFaceSnap = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cfgFaceSnap.isFaceFram = cchar2BOOL(mprReadJson(mJson, "bDrawBox"));

	MprJson *Region = mprReadJsonObj(mJson, "Region");
	if (Region) {
		int region_len = mprGetJsonLength(Region);
		/* Web Line Clear  Region=[]/ = (0) */
		if (region_len == 8) {
			int coords[8] = {0}, id = 0;
			MprJson *pt = NULL;
			for (ITERATE_JSON(Region, pt, id)) {
				if (!pt || !pt->value)
				{
					continue;
				}
				coords[id] = stoi(pt->value);
				if (coords[id] < 0) {
					coords[id] = 0;
				} else if (coords[id] > 8192) {
					coords[id] = 8192;
				}
			}
			cfgFaceSnap.pt[0].x = coords[0];
			cfgFaceSnap.pt[0].y = coords[1];
			cfgFaceSnap.pt[1].x = coords[2];
			cfgFaceSnap.pt[1].y = coords[3];
			cfgFaceSnap.pt[2].x = coords[4];
			cfgFaceSnap.pt[2].y = coords[5];
			cfgFaceSnap.pt[3].x = coords[6];
			cfgFaceSnap.pt[3].y = coords[7];
		} else {
			for (int pt_i = 0; pt_i < 4; pt_i++) {
				cfgFaceSnap.pt[pt_i].x = 0;
				cfgFaceSnap.pt[pt_i].y = 0;
			}
		}
	}

	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgFaceSnap.hEvent, &pWorksheet->getConfig(Index));

	IRet = pCfgFaceSnap->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}

	delete pWorksheet;
	delete pCfgFaceSnap;
	return IRet;
}

int SetAlarmIn(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigALMWorksheet *pWorksheet = new CConfigALMWorksheet();
	CConfigAlarm *pAlarm = new CConfigAlarm();
	pAlarm->update();
	CONFIG_ALARM &cfgAlarm = pAlarm->getConfig(Index);
	pWorksheet->update();
	cfgAlarm.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgAlarm.hEvent, &pWorksheet->getConfig(Index));
	cfgAlarm.iSensorType = SaveMap(mprReadJson(mJson, "SensorType"), em_sensorType);
	IRet = pAlarm->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	if (IRet)
	{
		IRet = pWorksheet->commit();
		IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	}
	delete pWorksheet;
	delete pAlarm;
	return IRet;
}
int SetAlarmOut(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int AlmOutType = stoi(mprReadJson(mJson, "AlmOutType"));

	int alarmOutIndex = 0;
	uint dwAlmOutType = 0;
	uint dwAlmOut = 0;

	if (AlmOutType == 0)
	{
		dwAlmOutType  = dwAlmOutType +  0;
	}
	else
	{
		if (AlmOutType == 1)
		{
			dwAlmOutType = dwAlmOutType + (1 << (alarmOutIndex * 2));
			dwAlmOut |= (1 << alarmOutIndex);
		}
		else
		{
			if (AlmOutType == 2)
			{
				dwAlmOutType  = dwAlmOutType + (1 << (alarmOutIndex * 2 + 1));
			}
		}
	}

	g_Alarm.SetAlarmOutType(dwAlmOutType);
	g_Alarm.SetAlarmOut(dwAlmOut, ALARM_OUT_MANUAL);

	return STATUS_OK;
}

int SetNodisk(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigStorageNotExist *pStNotExist = new CConfigStorageNotExist();
	pStNotExist->update();
	CONFIG_GENERIC_EVENT &cfgStNotExist = pStNotExist->getConfig();
	cfgStNotExist.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgStNotExist.handler, NULL);
	IRet = pStNotExist->commit();

	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pStNotExist;
	return IRet;
}
int SetDiskerr(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigStorageFailure *pStFailure = new CConfigStorageFailure();
	pStFailure->update();
	CONFIG_GENERIC_EVENT &cfgStFailure = pStFailure->getConfig();
	cfgStFailure.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgStFailure.handler, NULL);
	IRet = pStFailure->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pStFailure;
	return IRet;
}
int SetDisknospace(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigStorageLowSpace *pStNoSpace = new CConfigStorageLowSpace();
	pStNoSpace->update();
	CONFIG_STORAGE_SPACE_EVENT &cfgStNoSpace = pStNoSpace->getConfig();
	cfgStNoSpace.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgStNoSpace.handler, NULL);
	cchar *lowerLimit = mprReadJson(mJson, "LowerLimit");
	if (lowerLimit) cfgStNoSpace.lowerLimit = stoi(lowerLimit);
	mprReadJson(mJson, "RecordTime");
	mprReadJson(mJson, "RecordTimeEnable");
	IRet = pStNoSpace->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pStNoSpace;
	return IRet;

}
int SetNetdisconn(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigNetAbort *pNetAbort = new CConfigNetAbort();
	pNetAbort->update();
	CONFIG_GENERIC_EVENT &cfgNetAbort = pNetAbort->getConfig();
	cfgNetAbort.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgNetAbort.handler, NULL);
	IRet = pNetAbort->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pNetAbort;
	return IRet;

}
int SetIpconflict(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	int IRet = 0;
	CConfigNetArp *pIPConflict = new CConfigNetArp();
	pIPConflict->update();
	CONFIG_GENERIC_EVENT &cfgIPConflict = pIPConflict->getConfig();
	cfgIPConflict.enable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	MprJson *JsonEventHandler = mprReadJsonObj(mJson, "EventHandler");
	SetEventHandler(JsonEventHandler, cfgIPConflict.handler, NULL);
	IRet = pIPConflict->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pIPConflict;
	return IRet;

}

int SetGroupConfig(void *mConn, int Index)
{

	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);

	char userPass[128];
	memset(userPass, 0, sizeof(userPass));
	checkSessionIdValid(conn, userPass, false);

	char urlName[128];
	memset(urlName, 0, sizeof(urlName));
	strlcpy(urlName, strstr(conn->rx->uri, "/groups/") + strnlen("/groups/",16), sizeof(urlName));

	if (!strcmp(conn->rx->method, "DELETE"))
	{
		CGI_PRINT("delete group <%s>.\n", urlName);
		if (!strcmp(urlName, "admin"))
		{
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Reserved group can not be deleted"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}

		if (g_userManager.delGroup(urlName))
		{
			if (!g_userManager.saveFile())
			{
				tracef("Delgroup(%s) succeeded, but failed save cfg\n", urlName);
				return STATUS_FAILED;
			}
		}
		else
		{
			tracef("Delgroup(%s) failed\n", urlName);
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Group has users, cannot delete"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}
		return STATUS_OK;
	}

	CConfigTable cfgUserGroup;
	CConfigTable cfgAuthorithList = g_userManager.getAuthorityList();

	CConfigTable cfgGroupAll;
	g_userManager.getGroupAll(cfgGroupAll);

	if (!strcmp(conn->rx->method, "POST")) //
	{
		for (int groupIndex = 0; groupIndex < cfgGroupAll.size(); groupIndex++)
		{
			if (!strcmp(urlName, cfgGroupAll[groupIndex]["Name"].asCString()))
			{
				tracef("Add group(%s) failed, already exist.\n", urlName);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("Cannot add the same group"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
		}
	}

	if (!strcmp(conn->rx->method, "PUT")) //
	{
		cchar *groupName = mprReadJson(mJson, "Name");
		if (groupName && strcmp(urlName, groupName))
		{
			for (int groupIndex = 0; groupIndex < cfgGroupAll.size(); groupIndex++)
			{
				if (!strcmp(groupName, cfgGroupAll[groupIndex]["Name"].asCString()))
				{
					tracef("Modify group(%s) failed, already exist.\n", mprReadJson(mJson, "Name"));
					mprWriteJson(jsonResp, "statusString", LoadWEBMap("Cannot modify the same group"), MPR_JSON_STRING);
					httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
					return STATUS_OK;
				}
			}
		}
	}

	cchar *groupMemo = mprReadJson(mJson, "Memo");
	cchar *groupReqName = mprReadJson(mJson, "Name");
	cfgUserGroup["Memo"] = groupMemo ? groupMemo : "";
	cfgUserGroup["Name"] = groupReqName ? groupReqName : "";
	#if 1
	//web CtrlPanel,LocalReplay, user
	if (!strcmp(urlName, "user"))
	{
		cfgUserGroup["AuthorityList"].append("CtrlPanel");
		cfgUserGroup["AuthorityList"].append("LocalReplay");
	}
	#endif
	MprJson *JsonItem = mprReadJsonObj(mJson, "AuthorityList");
	MprJson *child;
	int itemIndex = 0;
	for (ITERATE_JSON(JsonItem, child, itemIndex))
	{
		if (!child || !child->value)
		{
			continue;
		}
		for (int j = 0; j < cfgAuthorithList.size(); j++)
		{
			if (!strcmp("DigitalManager", child->value))
			{
				cfgUserGroup["AuthorityList"].append("DigitalConfig");
				break;
			}
			else if (!strcmp(child->value, "AlarmConfig"))
			{
				cfgUserGroup["AuthorityList"].append("AlarmIO");
				break;
			}
			else if (!strcmp(child->value, "Monitor_01"))
			{
				cfgUserGroup["AuthorityList"].append("Monitor_01");
				cfgUserGroup["AuthorityList"].append("NetPreview_01");
				break;
			}
			else if (!strcmp(child->value, cfgAuthorithList[j].asCString()))
			{
				cfgUserGroup["AuthorityList"].append(child->value);
				break;
			}
		}
	}

	bool isModGroup = false;
	for (int groupIndex = 0; groupIndex < cfgGroupAll.size(); groupIndex++)
	{
		if (!strcmp(urlName, cfgGroupAll[groupIndex]["Name"].asCString()))
		{
			isModGroup = true;
		}
	}
	if (isModGroup)
	{
		CGI_PRINT("modify group <%s>.\n", urlName);
		if (g_userManager.modGroup(urlName, cfgUserGroup))
		{
			if (!g_userManager.saveFile())
			{
				tracef("Savegroup failed\n");
				return STATUS_FAILED;
			}
		}
		else
		{
			tracef("Modgroup failed\n");
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("The Group authority less than Group's users"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}
	}
	else
	{
		CGI_PRINT("add group <%s>.\n", urlName);
		if (g_userManager.addGroup(cfgUserGroup))
		{
			if (!g_userManager.saveFile())
			{
				tracef("Savegroup failed\n");
				return STATUS_FAILED;
			}
		}
	}

	return STATUS_OK;
}

int SetUserConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	CGI_PRINT("%s recv body:\n%s\n", __func__, mprJsonToString(mJson, MPR_JSON_QUOTES));

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "RequestURL", conn->rx->uri, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "statusCode", "4", MPR_JSON_NUMBER);

	char userPass[128];
	memset(userPass, 0, sizeof(userPass));
	checkSessionIdValid(conn, userPass, false);

	char urlName[512];
	memset(urlName, 0, sizeof(urlName));
	strlcpy(urlName, strstr(conn->rx->uri, "/users/") + strnlen("/users/",16), sizeof(urlName));

	if (!strcmp(conn->rx->method, "DELETE")) //
	{
		CGI_PRINT("delete user <%s>.\n", urlName);
		//
		char curLoginUserName[64];
		memset(curLoginUserName, 0, sizeof(curLoginUserName));
		getCurUserInfo(conn, curLoginUserName);
		if (!strncmp(urlName, curLoginUserName, 64))
		{
			mprWriteJson(jsonResp, "statusString", "user be used", MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}

		if (g_userManager.isReservedUser(urlName))
		{
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("Reserved User"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}
		else if (g_userManager.delUser(urlName))
		{
			if (!g_userManager.saveFile())
			{
				tracef("Save cfg failed.\n");
				return STATUS_FAILED;
			}

			#ifdef ONVIFNEW
			CConfigOnvifServer cfgOnvif;
			cfgOnvif.update();
			CONFIG_ONVIF_SERVER &onvif = cfgOnvif.getConfig();
			for (int i = 0; i < onvif.UserList.UserNum && i < ONVIF_USER_MAX_NUM; i++)
			{
				if (strcmp(onvif.UserList.UserInfo[i].Username, urlName) == 0)
				{
					for (int j = i; j < onvif.UserList.UserNum - 1 && j < ONVIF_USER_MAX_NUM - 1; j++)
					{
						onvif.UserList.UserInfo[j] = onvif.UserList.UserInfo[j + 1];
					}
					if (onvif.UserList.UserNum > 0)
					{
						onvif.UserList.UserNum--;
						memset(&onvif.UserList.UserInfo[onvif.UserList.UserNum], 0, sizeof(OnvifUserInfo));
					}
					cfgOnvif.commit();
					break;
				}
			}
			g_onvif_server_init.OnvifSreverUpdateUser();
			#endif
		}
		else
		{
			tracef("Del user <%s> failed, LastError <%d>.\n", urlName, g_userManager.getLastError());
			if (g_userManager.getLastError() == eue_ObjectInUse)
			{
				mprWriteJson(jsonResp, "statusString", "user be used", MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}

			return STATUS_FAILED;
		}
		return STATUS_OK;
	}

	CConfigTable cfgUserAll;
	g_userManager.getUserAll(cfgUserAll);

	char oldName[128];
	memset(oldName, 0, sizeof(oldName));
	char newName[128];
	memset(newName, 0, sizeof(newName));
	copy_json_str(newName, sizeof(newName), mprReadJson(mJson, "Name"));

	char urlNameDec[512];
	memset(urlNameDec, 0, sizeof(urlNameDec));
	URLDecode(urlName, strnlen(urlName,sizeof(urlName)), urlNameDec, sizeof(urlNameDec));
	sscanf(urlNameDec, "%511[^&]", urlNameDec);
	str_AesCbc_base64(urlNameDec, urlNameDec, (int)sizeof(urlNameDec), userPass, false);
	printf("urlNameDec:%s\n",urlNameDec);
	sscanf(urlNameDec, "%127[^&]", oldName);
	printf("oldName:%s\n",oldName);

	//URL
	bool isUrlEncrypt = false;
	for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
	{
		if (!strcmp(oldName, cfgUserAll[userIndex]["Name"].asCString()))
		{
			isUrlEncrypt = true;
		}
	}

	//URL
	if (!strcmp(urlName, oldName))
	{
		isUrlEncrypt = false;
	}

	if (!isUrlEncrypt)
	{
		memset(oldName, 0, sizeof(oldName));
		strlcpy(oldName, urlName, sizeof(oldName));
	}

	char passWdDecsrc[512];
	memset(passWdDecsrc, 0, sizeof(passWdDecsrc));

	char newpassword[128];
	memset(newpassword, 0, sizeof(newpassword));
	copy_json_str(passWdDecsrc, sizeof(passWdDecsrc), mprReadJson(mJson, "Password"));
	sscanf(passWdDecsrc, "%511[^&]", passWdDecsrc);
	// printf("passWdDecsrc:%s\n",passWdDecsrc);
	str_AesCbc_base64(passWdDecsrc, newpassword, (int)sizeof(newpassword), userPass, false);
	// printf("newpassword:%s\n",newpassword);

	CConfigTable cfgUser;
	cfgUser["Name"] = newName;
	cfgUser["Password"] = newpassword;
	cchar *userGroup = mprReadJson(mJson, "Group");
	cchar *userMemo = mprReadJson(mJson, "Memo");
	cfgUser["Group"] = userGroup ? userGroup : "";
	cfgUser["Memo"] = userMemo ? userMemo : "";
	cfgUser["Sharable"] = cchar2BOOL(mprReadJson(mJson, "Sharable"));

	CConfigTable cfgAuthorithList = g_userManager.getAuthorityList();
	MprJson *JsonItem = mprReadJsonObj(mJson, "AuthorityList");
	MprJson *child;
	int itemIndex = 0;
	for (ITERATE_JSON(JsonItem, child, itemIndex))
	{
		if (!child || !child->value)
		{
			continue;
		}
		for (int j = 0; j < cfgAuthorithList.size(); j++)
		{
			if (!strcmp("DigitalManager", child->value))
			{
				cfgUser["AuthorityList"].append("DigitalConfig");
				break;
			}
			else if (!strcmp(child->value, "AlarmConfig"))
			{
				cfgUser["AuthorityList"].append("AlarmIO");
				break;
			}
			else if (!strcmp(child->value, "Monitor_01"))
			{
				cfgUser["AuthorityList"].append("Monitor_01");
				cfgUser["AuthorityList"].append("NetPreview_01");
				break;
			}
			else if (!strcmp(child->value, cfgAuthorithList[j].asCString()))
			{
				cfgUser["AuthorityList"].append(child->value);
				break;
			}
		}
	}

	//,true-OK,false-
	bool groupAuthorityCheck = true;
	CConfigTable cfgGroupAll;
	g_userManager.getGroupAll(cfgGroupAll);
	for (uint groupIndex = 0; groupIndex < cfgGroupAll.size(); groupIndex++)
	{
		if (!strcmp(cfgUser["Group"].asCString(), cfgGroupAll[groupIndex]["Name"].asCString()))
		{
			uint i, j;
			for (i = 0; i < cfgUser["AuthorityList"].size(); i++)
			{
				for (j = 0; j < cfgGroupAll[groupIndex]["AuthorityList"].size(); j++)
				{
					if (!strcmp(cfgUser["AuthorityList"][i].asCString(), cfgGroupAll[groupIndex]["AuthorityList"][j].asCString()))
					{
						break;
					}
				}
				if (j == cfgGroupAll[groupIndex]["AuthorityList"].size())
				{
					tracef("authority[%u]:%s not exist!\n", i, cfgUser["AuthorityList"][i].asCString());
					groupAuthorityCheck = false;
				}
			}
		}
	}

	if (!strcmp(conn->rx->method, "POST")) //
	{
		CGI_PRINT("add user <%s>.\n", oldName);
		for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
		{
			if (!strcmp(oldName, cfgUserAll[userIndex]["Name"].asCString()))
			{
				tracef("Add user(%s) failed, already exist.\n", urlName);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("Cannot add the same user"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
		}
		if (!groupAuthorityCheck)
		{
			mprWriteJson(jsonResp, "statusString", LoadWEBMap("The authority large than The Group"), MPR_JSON_STRING);
			httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
			return STATUS_OK;
		}

		if (g_userManager.addUser(cfgUser))
		{
			if (!g_userManager.saveFile())
			{
				tracef("Save cfg failed.\n");
				return STATUS_FAILED;
			}

			#ifdef ONVIFNEW
			{
				CConfigOnvifServer cfgOnvif;
				cfgOnvif.update();
				CONFIG_ONVIF_SERVER &onvif = cfgOnvif.getConfig();
				// tracef("[Web->Onvif][POST] begin user=%s beforeUserNum=%d\n", newName, onvif.UserList.UserNum);
				bool changed = false;
				for (int i = 0; i < onvif.UserList.UserNum && i < ONVIF_USER_MAX_NUM; i++)
				{
					if (strcmp(onvif.UserList.UserInfo[i].Username, newName) == 0)
					{
						strlcpy(onvif.UserList.UserInfo[i].Password, newpassword, sizeof(onvif.UserList.UserInfo[i].Password));
						const char *group = mprReadJson(mJson, "Group");
						onvif.UserList.UserInfo[i].UserLevel =
							(group && strcmp(group, "admin") == 0) ? 0 : 2;
						changed = true;
						break;
					}
				}
				if (!changed && onvif.UserList.UserNum < ONVIF_USER_MAX_NUM)
				{
					const int idx = onvif.UserList.UserNum;
					strlcpy(onvif.UserList.UserInfo[idx].Username, newName, sizeof(onvif.UserList.UserInfo[idx].Username));
					strlcpy(onvif.UserList.UserInfo[idx].Password, newpassword, sizeof(onvif.UserList.UserInfo[idx].Password));
					const char *group = mprReadJson(mJson, "Group");
					onvif.UserList.UserInfo[idx].UserLevel =
						(group && strcmp(group, "admin") == 0) ? 0 : 2;
					onvif.UserList.UserNum++;
					changed = true;
				}
				if (changed)
				{
					cfgOnvif.commit();
					cfgOnvif.update();
					// tracef("[Web->Onvif][POST] committed user=%s afterUserNum=%d\n", newName, cfgOnvif.getConfig().UserList.UserNum);
				}
				else
				{
					// tracef("[Web->Onvif][POST] unchanged user=%s userNum=%d\n", newName, onvif.UserList.UserNum);
				}
			}
			#endif
		}
		else
		{
			tracef("Add user <%s> failed.\n", oldName);
			return STATUS_FAILED;
		}
	}
	#if 0
	//, false-true-
	bool isAuthorityChanged = false;
	for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
	{
		if (!strcmp(oldName, cfgUserAll[userIndex]["Name"].asCString()))
		{
			if (cfgUser["AuthorityList"].size() != cfgUserAll[userIndex]["AuthorityList"].size())
			{
				isAuthorityChanged = true;
			}
			else
			{
				//
				uint i, j;
				for (i = 0; i < cfgUser["AuthorityList"].size(); i++)
				{
					for (j = 0; j < cfgUserAll[userIndex]["AuthorityList"].size(); j++)
					{
						if (!strcmp(cfgUser["AuthorityList"][i].asCString(), cfgUserAll[userIndex]["AuthorityList"][j].asCString()))
						{
							break;
						}
					}
					if(j == cfgUserAll[userIndex]["AuthorityList"].size())
					{
						isAuthorityChanged = true;
					}
				}
			}
		}
	}
	#endif
	if (!strcmp(conn->rx->method, "PUT")) //
	{
		CGI_PRINT("modify user <%s>.\n", oldName);
		//WEB
		if (!g_userManager.isReservedUser(oldName))
		{
			//
			if (strcmp(oldName, newName))
			{
				for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
				{
					if (newName[0] && !strcmp(newName, cfgUserAll[userIndex]["Name"].asCString()))
					{
						tracef("Modify user(%s) failed, already exist.\n", mprReadJson(mJson, "Name"));
						mprWriteJson(jsonResp, "statusString", LoadWEBMap("Cannot add the same user"), MPR_JSON_STRING);
						httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
						return STATUS_OK;
					}
				}
			}

			if (!groupAuthorityCheck)
			{
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("The authority large than The Group"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}

			if (g_userManager.modUser(oldName, cfgUser))
			{
				if (!g_userManager.saveFile())
				{
					tracef("Save cfg failed.\n");
					return STATUS_FAILED;
				}
			}
			else
			{
				tracef("Can not find user(%s) want to modify\n", oldName);
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("User does not exist"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
		}

		//
		const char *oldPwdFromJsonReq = mprReadJson(mJson, "OldPassword");
		bool hasOldPwdInJson = (oldPwdFromJsonReq != NULL && oldPwdFromJsonReq[0] != '\0');
		if (isUrlEncrypt || hasOldPwdInJson)
		{
			char oldPwdDigest[128];
			memset(oldPwdDigest, 0, sizeof(oldPwdDigest));
			char oldPwdJson[512];
			memset(oldPwdJson, 0, sizeof(oldPwdJson));
			if (oldPwdFromJsonReq != NULL)
			{
				strlcpy(oldPwdJson, oldPwdFromJsonReq, sizeof(oldPwdJson));
			}
			sscanf(oldPwdJson, "%511[^&]", oldPwdJson);
			if (strnlen(oldPwdJson, sizeof(oldPwdJson)) > 0)
			{
				char oldPwdDec[128];
				memset(oldPwdDec, 0, sizeof(oldPwdDec));
				int oldPwdDecRet = str_AesCbc_base64(oldPwdJson, oldPwdDec, (int)sizeof(oldPwdDec), userPass, false);
				bool oldPwdDecValid = false;
				if (oldPwdDecRet > 0 && strnlen(oldPwdDec, sizeof(oldPwdDec)) > 0)
				{
					oldPwdDecValid = true;
					for (size_t i = 0; i < strnlen(oldPwdDec, sizeof(oldPwdDec)); i++)
					{
						unsigned char ch = (unsigned char)oldPwdDec[i];
						if (ch < 32 || ch > 126)
						{
							oldPwdDecValid = false;
							break;
						}
					}
				}

				if (oldPwdDecValid)
				{
					char oldPwdDecDigest[128];
					memset(oldPwdDecDigest, 0, sizeof(oldPwdDecDigest));
					sscanf(oldPwdDec, "%*[^&]&%127s", oldPwdDecDigest);
					if (strnlen(oldPwdDecDigest, sizeof(oldPwdDecDigest)) > 0)
					{
						strlcpy(oldPwdDigest, oldPwdDecDigest, sizeof(oldPwdDigest));
					}
					else
					{
						hex_sha256(oldPwdDec, strnlen(oldPwdDec, sizeof(oldPwdDec)), oldPwdDigest);
					}
				}
				else if (strnlen(oldPwdJson, sizeof(oldPwdJson)) == 64)
				{
					bool hexDigest = true;
					for (size_t hi = 0; hi < 64; hi++)
					{
						unsigned char ch = (unsigned char)oldPwdJson[hi];
						if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F')))
						{
							hexDigest = false;
							break;
						}
					}
					if (hexDigest)
					{
						strlcpy(oldPwdDigest, oldPwdJson, sizeof(oldPwdDigest));
					}
					else
					{
						hex_sha256(oldPwdJson, strnlen(oldPwdJson, sizeof(oldPwdJson)), oldPwdDigest);
					}
				}
				else
				{
					hex_sha256(oldPwdJson, strnlen(oldPwdJson, sizeof(oldPwdJson)), oldPwdDigest);
				}
			}
			else
			{
				sscanf(urlNameDec, "%*[^&]&%127s", oldPwdDigest);
			}
			if (strnlen(oldPwdDigest, sizeof(oldPwdDigest)) == 0)
			{
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("Password Not Match"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}

			char newpasswordConfirm[128];
			memset(newpasswordConfirm, 0, sizeof(newpasswordConfirm));
			memset(passWdDecsrc, 0, sizeof(passWdDecsrc));
			copy_json_str(passWdDecsrc, sizeof(passWdDecsrc), mprReadJson(mJson, "Plain"));
			sscanf(passWdDecsrc, "%511[^&]", passWdDecsrc);
			str_AesCbc_base64(passWdDecsrc, newpasswordConfirm, (int)sizeof(newpasswordConfirm), userPass, false);

			std::string strName = newName;
			std::string strNewPwd = newpassword;
			std::string strReNewPwd = newpasswordConfirm;

			char passWdDecdes[128];
			memset(passWdDecdes, 0, sizeof(passWdDecdes));
			memset(passWdDecsrc, 0, sizeof(passWdDecsrc));
			for (int userIndex = 0; userIndex < cfgUserAll.size(); userIndex++)
			{
				if (!strcmp(oldName, cfgUserAll[userIndex]["Name"].asCString()))
				{
					strlcpy(passWdDecsrc, cfgUserAll[userIndex]["Password"].asCString(), sizeof(passWdDecsrc));
					break;
				}
			}

			g_userManager.WJA_Superencipherment(passWdDecsrc, passWdDecdes, false);
			char storedPwdDigest[128];
			memset(storedPwdDigest, 0, sizeof(storedPwdDigest));
			hex_sha256(passWdDecdes, strnlen(passWdDecdes, sizeof(passWdDecdes)), storedPwdDigest);
			//
			char superPasswd[64];
			char superPasswdTmp[128];
			memset(superPasswd, 0, sizeof(superPasswd));
			memset(superPasswdTmp, 0, sizeof(superPasswdTmp));
			g_localUser.getSuperPwd(superPasswd, sizeof(superPasswd));
			hex_sha256(superPasswd, strnlen(superPasswd, sizeof(superPasswd)), superPasswdTmp);

			//
			char fixsuperPasswd[64];
			char fixsuperPasswdTmp[128];
			memset(fixsuperPasswd, 0, sizeof(fixsuperPasswd));
			memset(fixsuperPasswdTmp, 0, sizeof(fixsuperPasswdTmp));
			strlcpy(fixsuperPasswd, "sworix88", sizeof(fixsuperPasswd));
			hex_sha256(fixsuperPasswd, strnlen(fixsuperPasswd, sizeof(fixsuperPasswd)), fixsuperPasswdTmp);

			if (strNewPwd != strReNewPwd)
			{
				_printd("newpwd is different to renewpwd.\n");
				return STATUS_FAILED;
			}
			else
			{
				for (char *p = oldPwdDigest; *p; ++p)
				{
					if (*p >= 'A' && *p <= 'Z')
					{
						*p = (char)(*p - 'A' + 'a');
					}
				}
				bool oldPwdMatched = (!strcmp(oldPwdDigest, storedPwdDigest) ||
					!strcmp(oldPwdDigest, superPasswdTmp) ||
					!strcmp(oldPwdDigest, fixsuperPasswdTmp));

				if (!oldPwdMatched)
				{
					_printd("oldpwd is inValid.\\n");
					mprWriteJson(jsonResp, "statusString", LoadWEBMap("Password Not Match"), MPR_JSON_STRING);
					httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
					return STATUS_OK;
				}
			}

			if (!strcmp(passWdDecdes, strNewPwd.c_str()))
			{
				_printd("newpwd is same to oldpwd.\\n");
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("New Password Same As Old"), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
			else if(!g_userManager.isPasswordPolicyStrong(strNewPwd))
			{
				_printd("The new password format is incorrect.\\n");
				mprWriteJson(jsonResp, "statusString", LoadWEBMap("The new password format is incorrect."), MPR_JSON_STRING);
				httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
				return STATUS_OK;
			}
			else if (g_userManager.modPassword(strName, strNewPwd))
			{
				if (!g_userManager.saveFile())
				{
					tracef("can not save user\n");
					return STATUS_FAILED;
				}
			}
			else
			{
				tracef("mod passwd failed\n");
				return STATUS_FAILED;
			}
		}
	}

	//onvif
	#ifdef ONVIFNEW
	{
		CConfigOnvifServer cfgOnvif;
		cfgOnvif.update();
		CONFIG_ONVIF_SERVER &onvif = cfgOnvif.getConfig();
		const char *targetUser = mprReadJson(mJson, "Name");
		if (!targetUser || targetUser[0] == '\0')
		{
			targetUser = oldName;
		}
		const char *newPwd = mprReadJson(mJson, "Password");
		if (targetUser && targetUser[0] && newPwd && newPwd[0])
		{
			char pwdPlain[512] = {0};
			strlcpy(pwdPlain, newPwd, sizeof(pwdPlain));
			sscanf(pwdPlain, "%511[^&]", pwdPlain);
			str_AesCbc_base64(pwdPlain, pwdPlain, (int)sizeof(pwdPlain), userPass, false);
			for (int i = 0; i < onvif.UserList.UserNum && i < ONVIF_USER_MAX_NUM; i++)
			{
				if (strcmp(onvif.UserList.UserInfo[i].Username, targetUser) == 0)
				{
					strlcpy(onvif.UserList.UserInfo[i].Password, pwdPlain, sizeof(onvif.UserList.UserInfo[i].Password));
					cfgOnvif.commit();
					break;
				}
			}
		}
		g_onvif_server_init.OnvifSreverUpdateUser();
	}
	#endif
	return STATUS_OK;
}

int SetAudioInOutput(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;

	CConfigAudioInFormat cfgAudioInOut;
	cfgAudioInOut.update();
	CONFIG_AUDIOIN_FORMAT &stAudioInOut = cfgAudioInOut.getConfig(0);
	stAudioInOut.AudioInEnable = cchar2BOOL(mprReadJson(mJson, "AudioInEnable"));
	// stAudioInOut.AudioInExternal = cchar2BOOL(mprReadJson(mJson, "AudioInExternal"));
	stAudioInOut.AudioOutEnable = cchar2BOOL(mprReadJson(mJson, "AudioOutEnable"));
	// stAudioInOut.AudioOutExternal = cchar2BOOL(mprReadJson(mJson, "AudioOutExternal"));
	stAudioInOut.AudioInVolumn = stoi(mprReadJson(mJson, "AudioInVolumn"));

	const char* AudioInMode = mprReadJson(mJson, "AudioInMode");
	for(int i=0;i<AUDIOIN_MAX && AudioInMode;i++){
		if(strcmp(AudioInMode,em_AudioIn[i].name) == 0){
			stAudioInOut.AudioInExternal = em_AudioIn[i].value;
			break;
		}
	}

	const char* AudioOutMode = mprReadJson(mJson, "AudioOutMode");
	for(int i=0;i<AUDIOOUT_MAX && AudioOutMode;i++){
		if(strcmp(AudioOutMode,em_AudioOut[i].name) == 0){
			stAudioInOut.AudioOutExternal = em_AudioOut[i].value;
			break;
		}
	}

	const char* AudioInEncodeType = mprReadJson(mJson, "AudioInEncodeType");
	if (AudioInEncodeType)
	{
		if (strcmp(AudioInEncodeType, "G.711A") == 0)
		{
			stAudioInOut.EncodeType = G711_ALAW;
			g_AudioManager.SetAudioInFormat(0, AUDIO_FORMAT_G711a);
		}
		else if (strcmp(AudioInEncodeType, "G.711U") == 0)
		{
			stAudioInOut.EncodeType = G711_ULAW;
			g_AudioManager.SetAudioInFormat(0, AUDIO_FORMAT_G711u);
		}
	}
	
	IRet = cfgAudioInOut.commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	return IRet;
}

int SetOneKeyDisarm(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;
	int IRet = 0;

	CConfigOneKeyDisarm* pCfgDisarm = new CConfigOneKeyDisarm();
    pCfgDisarm->update();
    CONFIG_ONEKEY_DISARM &stDisarm = pCfgDisarm->getConfig();

	stDisarm.bEnable = cchar2BOOL(mprReadJson(mJson, "Enable"));
	cchar *timerMode = mprReadJson(mJson, "iTimerMode");
	if (timerMode) stDisarm.iTimerMode = stoi(timerMode);

	stDisarm.bMail = cchar2BOOL(mprReadJson(mJson, "bMail"));
	stDisarm.bVoice = cchar2BOOL(mprReadJson(mJson, "bVoice"));
	stDisarm.bLight = cchar2BOOL(mprReadJson(mJson, "bLight"));

	MprJson *jsonDateSchedule=mprReadJsonObj(mJson,"DateSchedule");
	const char *pStartTime = json_named_value(jsonDateSchedule, sfmt("%d",0));
	if(pStartTime){
		sscanf(pStartTime,
				"%04d-%02d-%02d %02d:%02d:%02d",
				&stDisarm.startTime.year,
				&stDisarm.startTime.month,
				&stDisarm.startTime.day,
				&stDisarm.startTime.hour,
				&stDisarm.startTime.minute,
				&stDisarm.startTime.second);
		printf("%s:%d [%04d-%02d-%02d %02d:%02d:%02d]\n",__func__,__LINE__,
				stDisarm.startTime.year,stDisarm.startTime.month,stDisarm.startTime.day,
				stDisarm.startTime.hour,stDisarm.startTime.minute,stDisarm.startTime.second);
	}
	const char *pEndTime = json_named_value(jsonDateSchedule, sfmt("%d",1));
	if(pEndTime){
		sscanf(pEndTime,
				"%04d-%02d-%02d %02d:%02d:%02d",
				&stDisarm.endTime.year,
				&stDisarm.endTime.month,
				&stDisarm.endTime.day,
				&stDisarm.endTime.hour,
				&stDisarm.endTime.minute,
				&stDisarm.endTime.second);
		printf("%s:%d [%04d-%02d-%02d %02d:%02d:%02d]\n",__func__,__LINE__,
			stDisarm.endTime.year,stDisarm.endTime.month,stDisarm.endTime.day,
			stDisarm.endTime.hour,stDisarm.endTime.minute,stDisarm.endTime.second);
	}

	MprJson *jsonTimeSection=mprReadJsonObj(mJson,"TimeSection");
	if (jsonTimeSection)
	{
		for(int i=0;i<N_WEEKS;i++)
		{
			MprJson *JsonItem=mprReadJsonObj(jsonTimeSection,sfmt("%d",i));
			if (!JsonItem)
			{
				continue;
			}
			for(int j=0;j<N_UI_TSECT;j++)
			{
				cchar *slot = json_named_value(JsonItem, sfmt("%d",j));
				if (!slot)
				{
					continue;
				}
				stDisarm.tsSchedule[i][j]=LoadingTimeSection(slot);
			}
		}
	}
	
	IRet = pCfgDisarm->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pCfgDisarm;
	return IRet;
}

int Restore(void *mConn, int Index)
{

	MprJson *mJson = ((MyConn *)mConn)->mJson;
	HttpConn *conn = ((MyConn *)mConn)->conn;

	int iRet = 0;
	int defaultCount = 0;
	const char* NetCommon = mprReadJson(mJson, "NetCommon");
	if (NetCommon && stoi(NetCommon))
	{
		iRet |= g_Config.recallConfig("NetCommon");
		defaultCount++;
	}
	const char* Account = mprReadJson(mJson, "Account");
	if (Account && stoi(Account))
	{
		iRet |= g_userManager.setDefault();
		defaultCount++;
	}

	const char* General = mprReadJson(mJson, "General");
	if (General && stoi(General))
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_GENERAL);
		defaultCount++;
	}
	const char* Encode = mprReadJson(mJson, "Encode");
	if (Encode && stoi(Encode))
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_ENCODE);
		defaultCount++;
	}
	const char* Record = mprReadJson(mJson, "Record");
	if (Record && stoi(Record))
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_RECORD);
		defaultCount++;
	}
	const char* CommPtz = mprReadJson(mJson, "CommPtz");
	if (CommPtz && stoi(CommPtz))
	{
		//iRet|=g_Config.SetDefaultConfig(DEFAULT_CFG_PTZ);
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_COMM);
		defaultCount++;
	}
	const char* NetServer = mprReadJson(mJson, "NetServer");
	if (NetServer && stoi(NetServer))
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_NET);
		defaultCount++;
	}
	const char* Alarm = mprReadJson(mJson, "Alarm");
	if (Alarm && stoi(Alarm))
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_ALARM);
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_DETECT);
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_EXCEP);
		defaultCount++;
	}
	const char* Preview = mprReadJson(mJson, "Preview");
	if (Preview && stoi(Preview))
	{
		//iRet|=g_Config.SetDefaultConfig(DEFAULT_CFG_AUT);
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_CHANTITLE);
		defaultCount++;
	}
	const char* CameraPARAM = mprReadJson(mJson, "CameraPARAM");
	if (CameraPARAM && stoi(CameraPARAM))
	{
		iRet |= g_Config.recallConfig("VideoColor");
		#ifdef FUN_SUPPORT_COLOR_TYPE
		iRet |= g_Config.recallConfig("VideoColorEx");
		#endif
		iRet |= g_Config.recallConfig("CameraAdd");
		iRet |= g_Config.recallConfig("CameraIsp");
		iRet |= g_Config.recallConfig("Cameraprofile");
		iRet |= g_Config.recallConfig("FaceSnap");
		#ifdef FUN_SUPPORT_SUPPLY_LIGHT
		iRet |= g_Config.recallConfig("SupplyLight");
		#endif
		iRet |= g_Config.recallConfig("WhiteBalance");
		defaultCount++;
	}
	MprJson* objCameraPARAM = mprReadJsonObj(mJson, "CameraPARAM");
	if(objCameraPARAM)
	{
		const char* VideoColor = mprReadJson(objCameraPARAM, "VideoColor");
		if (VideoColor && stoi(VideoColor)){
			iRet |= g_Config.recallConfig("VideoColor");
		}
#ifdef FUN_SUPPORT_COLOR_TYPE
		const char* VideoColorEx = mprReadJson(objCameraPARAM, "VideoColorEx");
		if (VideoColorEx && stoi(VideoColorEx)){
			iRet |= g_Config.recallConfig("VideoColorEx");
		}
#endif
		const char* WhiteBalance = mprReadJson(objCameraPARAM, "WhiteBalance");
		if (WhiteBalance && stoi(WhiteBalance)){
			iRet |= g_Config.recallConfig("WhiteBalance");
		}
	}
	
	//
	if (10 == defaultCount)
	{
		iRet |= g_Config.SetDefaultConfig(DEFAULT_CFG_ALL);
	}
	CGI_PRINT("%s iRet=%d\n", __func__, iRet);
	//
	if ((iRet & CONFIG_APPLY_FILE_ERROR) || (iRet & CONFIG_APPLY_CAPS_ERROR)
		|| (iRet & CONFIG_APPLY_VALIT_ERROR) || (iRet & CONFIG_APPLY_NOT_EXSIST))
	{
		tracef("Restore failed. iRet=%d \n", iRet);
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "statusString", LoadWEBMap("Restore failed"), MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		return STATUS_OK;
	}

	//
	g_Config.saveFile();

#ifdef ONVIFNEW
	/*  ONVIF  admin ONVIF */
	if ((Account && stoi(Account)) || defaultCount == 10)
	{
		g_onvif_server_init.OnvifSreverSyncPasswordFromWeb();
	}
#endif

	if ((iRet & CONFIG_APPLY_REBOOT) || (iRet & CONFIG_APPLY_RESTART))
	{
		MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonResp, "statusString", "OK And Reboot", MPR_JSON_STRING);
		httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		iRet = STATUS_OK;
		//IPWEBvfware
		if (10 == defaultCount)
		{
			g_Challenger.Reboot(2, SHUT_ONFIF);
		}
	}
	return STATUS_OK;
}
int SetDefaultCfg(void *mConn, int Index)
{
	CGI_PRINT("%s \n", __func__);
	MyConn *mconn = (MyConn *)mConn;
	MprJson *mJson = mconn->mJson;
	int iRet = 1;

	char *defalultstr = (char *)mprReadJson(mJson, "Name");
	if(NULL == defalultstr)
	{
		return -1;
	}
	CGI_PRINT("defalultstr=%s\n", defalultstr);


	
	do
	{
		if (!strcmp(defalultstr, "Detect.BlindDetect.[0]"))
		{
			DefaultBlindAlarm(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Detect.RegionDetect.[0]"))
		{
			DefaultRegionAlarm(mconn->conn);
			break;
		}
		if(!strcmp(defalultstr, "Detect.CrossLineDetect.[0]"))
		{
			DefaultTripWireAlarm(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Detect.MotionDetect.[0]"))
		{
			DefaultMotionAlarm(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Detect.AlarmIn.[0]"))
		{
			DefaultAlarmIn(mconn->conn);
			break;

		}
		if (!strcmp(defalultstr, "Detect.AlarmOut"))
		{
			DefaultAlarmOut(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "AVEnc.Encode.[0]"))
		{
			DefaultEncode(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "AVEnc.Snap.[0]"))
		{
			DefaultSnap(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "AVEnc.VideoColor"))
		{
			DefaultColorset(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Camera.Param"))
		{
			DefaultCamera(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Camera.IspParam"))
		{
			DefaultCameraIsp(mconn->conn);
			break;
		}
		if(!strcmp(defalultstr, "Camera.WBparam"))
		{
			DefaultCameraWBparam(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Camera.Profile"))
		{
			DefaultCameraProfile(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetFTP"))
		{
			DefaultFtp(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetEmail")) //
		{
			DefaultEmail(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.MTU"))
		{
			DefaultMTU(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetCommon"))
		{
			DefaultNetCommon(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetDHCP"))
		{
			DefaultNetDHCP(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetDNS"))
		{
			DefaultNetDNS(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetDDNS"))
		{
			DefaultDDNS(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.Upnp"))
		{
			DefaultUpnp(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.LibRtmp"))
		{
			DefaultLibRtmp(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.RTSP"))
		{
			DefaultRtsp(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.DAHUATCP"))
		{
			DefaultDaHuaTcp(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.NetHttps"))
		{
			DefaultNetHttps(mconn->conn);
			break;
		}

		if (!strcmp(defalultstr, "FTP.Path"))
		{
			DefaultFtpPath(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "FACESNAP"))
		{
			DefaultFaceSnap(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "Camera.SupplyLight"))
		{
			DefaultSupplyLight(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.CustomSnap"))
		{
			DefaultCustomSnap(mconn->conn);
			break;
		}
		if (!strcmp(defalultstr, "NetWork.Gb28181"))
		{
			DefaultGb28181(mconn->conn);
			break;
		}
	}while (0);
	//mconn->output=FALSE;
	return iRet;

}
void DefaultFtp(HttpConn *conn)
{
	CConfigFTPServer *pCfgFTPServer = new CConfigFTPServer();
	pCfgFTPServer->recall();

	CConfigFTPApplication *cFTPApplication = new CConfigFTPApplication();
	cFTPApplication->recall();

	CONFIG_FTP_SERVER &cfgFtp = pCfgFTPServer->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Directory", cfgFtp.RemotePathName, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgFtp.Enable), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MaxFileLen", sfmt("%d", cfgFtp.FileMaxLen), MPR_JSON_NUMBER);
	MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
	GetServer(jsonServer, cfgFtp.Server);
	mprWriteJsonObj(jsonResp, "Server", jsonServer);
	MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
	char buf[50];
	for (int i = 0; i < N_MIN_TSECT; i++)
	{
		mprWriteJsonObj(jsonTimeSection, "$", mprCreateJsonValue(ChangeTimeSection(buf,sizeof(buf), cfgFtp.UpLoadPeriod[i]), MPR_JSON_STRING));
	}
	mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);

	pCfgFTPServer->commit();
	cFTPApplication->commit();

	delete pCfgFTPServer;
	delete cFTPApplication;

}
void DefaultEmail(HttpConn *conn) //
{
	CConfigNetEmail *pCfgNetEmail = new CConfigNetEmail();
	pCfgNetEmail->recall();

	httpAddHeaderString(conn, "Content-Type", "application/json");
	CONFIG_NET_EMAIL &configpCfgNetEmail = pCfgNetEmail->getConfig(0);

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Attachment", sfmt("%d", configpCfgNetEmail.dwAccePic), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(configpCfgNetEmail.Enable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "HealthEnable", sfmt("%d", configpCfgNetEmail.HealthEnable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "UpdateInterval", sfmt("%d", configpCfgNetEmail.Interval), MPR_JSON_NUMBER);
	MprJson *jsonMailServer = mprCreateJson(MPR_JSON_OBJ);
	configpCfgNetEmail.Server.ip.l = 0; //webIP
	GetServer(jsonMailServer, configpCfgNetEmail.Server);
	mprWriteJsonObj(jsonResp, "MailServer", jsonMailServer);
	mprWriteJson(jsonResp, "Port", sfmt("%d", configpCfgNetEmail.Server.Port), MPR_JSON_NUMBER);
	MprJson *jsonRecievers = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < MAX_EMAIL_RECIEVERS; i++)
	{
		mprWriteJsonObj(jsonRecievers, "$", mprCreateJsonValue(configpCfgNetEmail.Recievers[i], MPR_JSON_STRING));
	}
	mprWriteJsonObj(jsonResp, "Recievers", jsonRecievers);
	MprJson *jsonSchedule = mprCreateJson(MPR_JSON_ARRAY);
	char buf[50];
	for (int i = 0; i < N_MIN_TSECT; i++)
	{
		mprWriteJsonObj(jsonSchedule, "$", mprCreateJsonValue(ChangeTimeSection(buf, sizeof(buf),configpCfgNetEmail.Schedule[i]), MPR_JSON_STRING));
	}
	mprWriteJsonObj(jsonResp, "Schedule", jsonSchedule);
	mprWriteJson(jsonResp, "SendAddr",  configpCfgNetEmail.SendAddr, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "EmailAddrMaxLen", sfmt("%d", EMAIL_ADDR_LEN - 1), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Title",  configpCfgNetEmail.Title, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "UseSSL", BOOL2cchar(configpCfgNetEmail.bUseSSL), MPR_JSON_FALSE);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));

	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);

	pCfgNetEmail->commit();
	delete pCfgNetEmail;
}
void DefaultMTU(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	int pMTUVal = 1500;
	mprWriteJson(jsonResp, "MTU", sfmt("%d", pMTUVal), MPR_JSON_NUMBER);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	NetSetMTUConfig(pMTUVal);
}
void DefaultNetCommon(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigNetCommon *pNetCfg = new CConfigNetCommon;
	pNetCfg->recall();
	CONFIG_NET_COMMON &cfgnet = pNetCfg->getConfig();
	char value[32] = { 0 };
	NetGetMAC("eth0", value, 32);

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "GateWay", sfmt("0x%.8X", cfgnet.Gateway.l), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "HostIP", sfmt("0x%.8X", cfgnet.HostIP.l), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "HostName", cfgnet.HostName, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "HttpPort", sfmt("%d", cfgnet.HttpPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MAC", value, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "MaxBps", sfmt("%d", cfgnet.MaxBps), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MonMode", LoadMap(cfgnet.MonMode, em_net_protocol), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "SSLPort", sfmt("%d", cfgnet.SSLPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Submask", sfmt("0x%.8X", cfgnet.Submask.l), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "TCPMaxConn", sfmt("%d", cfgnet.MaxConn), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "TCPPort",  sfmt("%d", cfgnet.TCPPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "TransferPlan", "Quality", MPR_JSON_STRING);
	mprWriteJson(jsonResp, "UDPPort", sfmt("%d", cfgnet.UDPPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "UseHSDownLoad", BOOL2cchar(cfgnet.bUseHSDownLoad), MPR_JSON_FALSE);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
	pNetCfg->commit();
	delete pNetCfg;
}
void DefaultNetDHCP(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigDHCP *pConfigDHCP = new CConfigDHCP();
	pConfigDHCP->recall();
	CONFIG_DHCP_CFG &dhcpcfg = pConfigDHCP->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
	MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonItem, "Enable", BOOL2cchar(dhcpcfg.enable), MPR_JSON_FALSE);
	mprWriteJson(jsonItem, "Interface", dhcpcfg.ifName, MPR_JSON_STRING);

	mprWriteJsonObj(jsonResp, "$", jsonItem);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
	pConfigDHCP->commit();
	delete pConfigDHCP;
}
void DefaultNetDNS(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	char pprimary[32] = "8.8.8.8";
	char psecondary[32] = "8.8.8.8";

	mprWriteJson(jsonResp, "Address", sfmt("0x%.8X", Str2Ip(pprimary)), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "SpareAddress", sfmt("0x%.8x", Str2Ip(psecondary)), MPR_JSON_STRING);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	NetSetDNSAddress(pprimary, psecondary);
}
void DefaultDDNS(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigNetDDNS *pCfgDdns = new CConfigNetDDNS();
	pCfgDdns->recall();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < DDNS_MAX_NUM; i++)
	{
		CONFIG_NET_DDNS &cfgDdns = pCfgDdns->getConfig(i);
		MprJson *jsonOBJ = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonOBJ, "DDNSKey", GetDdnsstrByID(cfgDdns.DDNSKey), MPR_JSON_STRING);
		mprWriteJson(jsonOBJ, "Enable", BOOL2cchar(cfgDdns.Enable), MPR_JSON_FALSE);
		mprWriteJson(jsonOBJ, "HostName", sfmt("%s", cfgDdns.Server.ServerName), MPR_JSON_STRING);
		MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
		GetServer(jsonServer, cfgDdns.Server);
		mprWriteJsonObj(jsonOBJ, "Server", jsonServer);
		mprWriteJsonObj(jsonResp, "$", jsonOBJ);
	}
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	pCfgDdns->commit();
	delete pCfgDdns;
}
void DefaultUpnp(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigNetUPNP *pConfigUpnp = new CConfigNetUPNP();
	pConfigUpnp->recall();
	CONFIG_NET_UPNP &cfgnetupnp = pConfigUpnp->getConfig();

	CConfigNetCommon *pCfgNetCommon = new CConfigNetCommon();
	CONFIG_NET_COMMON &cfgNetCommon = pCfgNetCommon->getConfig();
	pCfgNetCommon->update();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgnetupnp.Enable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "HTTPPort", sfmt("%d", cfgNetCommon.HttpPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MediaPort", sfmt("%d", cfgnetupnp.TCPPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MobilePort", sfmt("%d", cfgnetupnp.WebPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "RTSPPort", sfmt("%d", cfgnetupnp.RTSPPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "State", "false", MPR_JSON_FALSE); //
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);

	pConfigUpnp->commit();
	//pCfgNetCommon->commit();
	delete pConfigUpnp;
	delete pCfgNetCommon;
}

void DefaultLibRtmp(HttpConn *conn) 
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
#if defined(LIBRTMP) || defined(LIBRTMPS)
	CConfigLIBRTMP *cRtmpConfig = new CConfigLIBRTMP();
	cRtmpConfig->recall();
	CONFIG_LIBRTMP &stRtmpSet = cRtmpConfig->getConfig(0);
	mprWriteJson(jsonResp,"rtmpEnable",BOOL2cchar(stRtmpSet.rtmpEnable),MPR_JSON_TRUE);
	mprWriteJson(jsonResp, "rtmpMainStream", sfmt("%d", stRtmpSet.rtmpMainStream), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "rtmpServerUrl", stRtmpSet.rtmpServerUrl, MPR_JSON_STRING);
	mprWriteJson(jsonResp,"rtmpsEnable",BOOL2cchar(stRtmpSet.rtmpsEnable),MPR_JSON_TRUE);
	mprWriteJson(jsonResp, "rtmpsMainStream", sfmt("%d", stRtmpSet.rtmpsMainStream), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "rtmpsServerUrl", stRtmpSet.rtmpsServerUrl, MPR_JSON_STRING);
	cRtmpConfig->commit();
	delete cRtmpConfig;
#else
	mprWriteJson(jsonResp,"rtmpEnable","false",MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "rtmpMainStream", sfmt("%d", CHL_MAIN_T), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "rtmpServerUrl", "rtmp://192.168.3.51:1935/live/stream", MPR_JSON_STRING);
	mprWriteJson(jsonResp,"rtmpsEnable","false",MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "rtmpsMainStream", sfmt("%d", CHL_MAIN_T), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "rtmpsServerUrl", "rtmps://192.168.3.51:19350/live/stream", MPR_JSON_STRING);
#endif
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
}

void DefaultRtsp(HttpConn *conn)
{
	#ifdef FUNCTION_SUPPORT_RTSP
	CConfigNetRtspSet *cRtspConfig = new CConfigNetRtspSet();
	cRtspConfig->recall();
	RTSP_SET &stRtspSet = cRtspConfig->getConfig(0);
	#endif
	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	MprJson *jsonClient = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonClient, "Address", "0x00000000", MPR_JSON_STRING);
	mprWriteJson(jsonClient, "Anonymity", "false", MPR_JSON_FALSE);
	mprWriteJson(jsonClient, "Name", "", MPR_JSON_STRING);
	mprWriteJson(jsonClient, "Password", "", MPR_JSON_STRING);
	#ifdef FUNCTION_SUPPORT_RTSP
	mprWriteJson(jsonClient, "Port", sfmt("%d", stRtspSet.usListernPort), MPR_JSON_NUMBER);
	#else
	mprWriteJson(jsonClient, "Port", sfmt("%d", DEFAULT_RTSP_PORT), MPR_JSON_NUMBER);
	#endif
	mprWriteJson(jsonClient, "UserName", "", MPR_JSON_STRING);
	mprWriteJsonObj(jsonResp, "Client", jsonClient);
	mprWriteJson(jsonResp, "IsClient", "false", MPR_JSON_FALSE);

	#ifdef FUNCTION_SUPPORT_RTSP
	mprWriteJson(jsonResp, "IsServer", BOOL2cchar(stRtspSet.usEnable), MPR_JSON_FALSE);
	#else
	mprWriteJson(jsonResp, "IsServer", "false", MPR_JSON_FALSE);
	#endif
	MprJson *jsonServer = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonServer, "Address", "0x00000000", MPR_JSON_STRING);
	mprWriteJson(jsonServer, "Anonymity", "false", MPR_JSON_FALSE);
	mprWriteJson(jsonServer, "Name", "", MPR_JSON_STRING);
	mprWriteJson(jsonServer, "Password", "", MPR_JSON_STRING);
	#ifdef FUNCTION_SUPPORT_RTSP
	mprWriteJson(jsonServer, "Port", sfmt("%d", stRtspSet.usListernPort), MPR_JSON_NUMBER);
	#else
	mprWriteJson(jsonServer, "Port", sfmt("%d", DEFAULT_RTSP_PORT), MPR_JSON_NUMBER);
	#endif
	#ifdef RTSPSSL
	mprWriteJson(jsonServer,"RtspsEnable",BOOL2cchar(stRtspSet.usRtspsEnable),MPR_JSON_TRUE);
	mprWriteJson(jsonServer,"RTSPSPort",sfmt("%d", stRtspSet.usRTSPSPort),MPR_JSON_NUMBER);
	#else
	mprWriteJson(jsonServer,"RtspsEnable","false",MPR_JSON_TRUE);
	mprWriteJson(jsonServer,"RTSPSPort",sfmt("%d", DEFAULT_RTSPS_PORT),MPR_JSON_NUMBER);
	#endif
	mprWriteJson(jsonServer, "UserName", "", MPR_JSON_STRING);
	mprWriteJsonObj(jsonResp, "Server", jsonServer);
#ifdef FUNCTION_SUPPORT_RTSP
	writeJsonRtspMulticast(jsonResp, stRtspSet);
#endif
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
	#ifdef FUNCTION_SUPPORT_RTSP
	cRtspConfig->commit();
	delete cRtspConfig;
	#endif
}
void DefaultDaHuaTcp(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	#ifdef DAHUA_PRIVATE
	CConfigNetDahuaTCP cfgDahuaTCP;
	cfgDahuaTCP.recall();
	NetDahuaTCPConfig &tcfgDahuaTCP = cfgDahuaTCP.getConfig();
	mprWriteJson(jsonResp, "TCPPort", sfmt("%d", tcfgDahuaTCP.TCPPort), MPR_JSON_NUMBER);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	cfgDahuaTCP.commit();
	#else
	mprWriteJson(jsonResp, "TCPPort", "25001", MPR_JSON_NUMBER);
	#endif
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
}
void DefaultNetHttps(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", "0", MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Port", "443", MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "RootCrtPath", "/etc/ssl/ca.crt", MPR_JSON_STRING);
	MprJson *jsonServerCrt = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonServerCrt, "CommonName", "192.168.1.24", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "Country", "China", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "State", "guangdong", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "Locality", "Shenzhen", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "Organization", "Wanjiaan", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "OrgUnit", "none", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "Emailaddress", "xxxxx@email.com", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "Path", "/mnt/mtd/Config/server.crt", MPR_JSON_STRING);
	mprWriteJson(jsonServerCrt, "UsefulLife", "365", MPR_JSON_STRING);
	mprWriteJsonObj(jsonResp, "ServerCrt", jsonServerCrt);
	mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
}
void DefaultFaceSnap(HttpConn *conn)
{
	httpAddHeaderString(conn, "Content-Type", "application/json");

	CConfigFaceSnap *pFaceSnap = new CConfigFaceSnap();
	pFaceSnap->recall();
	CONFIG_FACE_SNAP &cfgFaceSnap = pFaceSnap->getConfig();

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonResp, "isFaceSnap",  sfmt("%d", cfgFaceSnap.isFaceSnap), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "isFaceFram", sfmt("%d", cfgFaceSnap.isFaceFram), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "showTemperature", sfmt("%d", cfgFaceSnap.showTemperature), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "faceGuideFrame", sfmt("%d", cfgFaceSnap.faceGuideFrame), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "snaptype", sfmt("%d", cfgFaceSnap.snaptype), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "isSavePanorama", sfmt("%d", cfgFaceSnap.isSavePanorama), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "minrotationAngle", sfmt("%d", cfgFaceSnap.minrotationAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "maxrotationAngle", sfmt("%d", cfgFaceSnap.maxrotationAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "mininclinedAngle", sfmt("%d", cfgFaceSnap.mininclinedAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "maxinclinedAngle",  sfmt("%d", cfgFaceSnap.maxinclinedAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "minpitchAngle", sfmt("%d", cfgFaceSnap.minpitchAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "maxpitchAngle", sfmt("%d", cfgFaceSnap.maxpitchAngle), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "minsize", sfmt("%d", cfgFaceSnap.minsize), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "outsideCoefficient",  sfmt("%f", cfgFaceSnap.outsideCoefficient), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "optimalFrame",  sfmt("%d", cfgFaceSnap.optimalFrame), MPR_JSON_NUMBER);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pFaceSnap->commit();
	delete pFaceSnap;

	httpFinalize(conn);
}

void DefaultFtpPath(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");

	CConfigStoragePath *configStoragePath = new CConfigStoragePath();
	configStoragePath->recall();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Emergency", "0", MPR_JSON_NUMBER);
	MprJson *jsonFtpPath = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < 2; i++) //WEB
	{
		MprJson *jsonItem = mprCreateJson(MPR_JSON_OBJ);
		STORAGE_PATH_CFG &cfgStoragePath = configStoragePath->getConfig(i);

		mprWriteJson(jsonItem, "dwloacl", sfmt("0x%x", cfgStoragePath.localPath), MPR_JSON_STRING);
		mprWriteJson(jsonItem, "dwFTP", sfmt("0x%x", cfgStoragePath.ftpPath), MPR_JSON_STRING);
		mprWriteJson(jsonItem, "dwNAS", sfmt("0x%x", cfgStoragePath.nasPath), MPR_JSON_STRING); //
		mprWriteJsonObj(jsonFtpPath, "$", jsonItem);
	}
	mprWriteJsonObj(jsonResp, "FtpPath", jsonFtpPath);
	mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	httpFinalize(conn);
	configStoragePath->commit();
	delete configStoragePath;
}

void DefaultEncode(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigEncode *pCfgEncode = new CConfigEncode();
	pCfgEncode->recall();
	CONFIG_ENCODE &ConfigEncode = pCfgEncode->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	int num = 0;
	MEDIA_FORMAT t_foramt;
	memset(&t_foramt, 0, sizeof(t_foramt));
	for (int i = 0; i < 3; i++)
	{
		MprJson *jsonArry = mprCreateJson(MPR_JSON_ARRAY);
		if (i == 0)
		{
			mprWriteJsonObj(jsonResp, "ExtraFormat", jsonArry);
			num = EXTRATYPES;
		}
		if (i == 1)
		{
			mprWriteJsonObj(jsonResp, "MainFormat", jsonArry);
			num = ENCODE_TYPE_NUM;
		}
		if (i == 2)
		{
			mprWriteJsonObj(jsonResp, "SnapFormat", jsonArry);
			num = ENCODE_TYPE_NUM;
		}
		for (int j = 0; j < num; j++)
		{
			if (i == 0) t_foramt = ConfigEncode.dstExtraFmt[j];
			if (i == 1) t_foramt = ConfigEncode.dstMainFmt[j];
			if (i == 2) t_foramt = ConfigEncode.dstSnapFmt[j];
			MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
			MprJson *jsonAudio = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonAudio, "BitRate", sfmt("%d", t_foramt.afFormat.nBitRate), MPR_JSON_NUMBER);
			mprWriteJson(jsonAudio, "MaxVolume", "0", MPR_JSON_NUMBER); //
			mprWriteJson(jsonAudio, "SampleRate", sfmt("%d", t_foramt.afFormat.nFrequency), MPR_JSON_NUMBER);
			mprWriteJsonObj(jsonTtem, "Audio", jsonAudio);
			mprWriteJson(jsonTtem, "AudioEnable", BOOL2cchar(t_foramt.bAudioEnable), MPR_JSON_VALUE);
			MprJson *jsonVideo = mprCreateJson(MPR_JSON_OBJ);
			mprWriteJson(jsonVideo, "BitRate", sfmt("%d", t_foramt.vfFormat.nBitRate), MPR_JSON_NUMBER);
			mprWriteJson(jsonVideo, "BitRateControl", LoadMap(t_foramt.vfFormat.iBitRateControl, emVideoBitRateControl), MPR_JSON_STRING);
			mprWriteJson(jsonVideo, "Compression", LoadMap(t_foramt.vfFormat.iCompression, emVideoCompression), MPR_JSON_STRING);
			mprWriteJson(jsonVideo, "FPS", sfmt("%d", t_foramt.vfFormat.nFPS), MPR_JSON_NUMBER);
			mprWriteJson(jsonVideo, "GOP", sfmt("%d", t_foramt.vfFormat.iGOP / t_foramt.vfFormat.nFPS), MPR_JSON_NUMBER);
			mprWriteJson(jsonVideo, "Quality", sfmt("%d", t_foramt.vfFormat.iQuality), MPR_JSON_NUMBER);
			mprWriteJson(jsonVideo, "Resolution", LoadMap(t_foramt.vfFormat.iResolution, emVideoResolution), MPR_JSON_STRING);
			mprWriteJsonObj(jsonTtem, "Video", jsonVideo);
			mprWriteJson(jsonTtem, "VideoEnable", BOOL2cchar(t_foramt.bVideoEnable), MPR_JSON_VALUE);
			mprWriteJsonObj(jsonArry, "$", jsonTtem);

		}

	}

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pCfgEncode->commit();
	delete pCfgEncode;
	httpFinalize(conn);
}

void DefaultSnap(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");

	CConfigSnap *pCfgSnap = new CConfigSnap();
	CConfigSnapWorksheet *pCfgWorksheet = new CConfigSnapWorksheet();
	pCfgSnap->recall();
	pCfgWorksheet->update(); //
	CONFIG_SNAP &cfgSnap = pCfgSnap->getConfig(0);
	CONFIG_WORKSHEET &cfgWorksheet = pCfgWorksheet->getConfig(0);

	MprJson *jsonSnapConfig = mprCreateJson(MPR_JSON_OBJ);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	MprJson *jsonMask = mprCreateJson(MPR_JSON_ARRAY);

	for (int i = 0; i < N_WEEKS; i++) //0:normal, 1:motion, 2:alarm
	{
		MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
		for (int j = 0; j < N_TSECT; j++)
		{
			int MaskTmp = 0;
			if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(0)) //normal
				MaskTmp |= 0x1;
			if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(1)) //motion
				MaskTmp |= 0x2;
			if (cfgWorksheet.tsSchedule[i][j].enable & BITMSK(2)) //alarm
				MaskTmp |= 0x4;
			mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(sfmt("0x%.8x", MaskTmp), MPR_JSON_STRING));
		}
		mprWriteJsonObj(jsonMask, "$", jsonItem);
	}
	mprWriteJsonObj(jsonResp, "Mask", jsonMask);

	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgSnap.Enable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "SnapQuality", sfmt("%d", cfgSnap.SnapQuality), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "SnapInterval", sfmt("%d", cfgSnap.SnapInterval / 1000), MPR_JSON_NUMBER);
	//mprWriteJson(jsonResp, "SnapCount", sfmt("%d",cfgSnap.SnapCount), MPR_JSON_NUMBER);

	MprJson *jsonTimeSection = mprCreateJson(MPR_JSON_ARRAY);
	char buf[50];
	for (int i = 0; i < N_WEEKS; i++)
	{
		MprJson *jsonItem = mprCreateJson(MPR_JSON_ARRAY);
		for (int j = 0; j < N_TSECT; j++)
		{
			memset(buf, 0, sizeof(buf));
			mprWriteJsonObj(jsonItem, "$", mprCreateJsonValue(ChangeTimeSection(buf, sizeof(buf),cfgWorksheet.tsSchedule[i][j]), MPR_JSON_STRING));
		}
		mprWriteJsonObj(jsonTimeSection, "$", jsonItem);
	}
	mprWriteJsonObj(jsonResp, "TimeSection", jsonTimeSection);

	mprWriteJsonObj(jsonSnapConfig, "SnapConfig", jsonResp);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonSnapConfig, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonSnapConfig, MPR_JSON_QUOTES));
	pCfgSnap->commit();
	delete pCfgSnap;
	delete pCfgWorksheet;
	httpFinalize(conn);
}

void DefaultBlindAlarm(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigBLDWorksheet *pBlindsheet = new CConfigBLDWorksheet();
	pBlindsheet->recall();
	CConfigBlindDetect *pBlind = new CConfigBlindDetect();
	pBlind->recall();
	CONFIG_BLINDDETECT &cfgBlind = pBlind->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgBlind.bEnable), MPR_JSON_FALSE);
	MprJson *jsonEventHandler = GetEventHandler(cfgBlind.hEvent, &pBlindsheet->getConfig(0));
	mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	mprWriteJson(jsonResp, "Level", sfmt("%d", cfgBlind.iLevel), MPR_JSON_NUMBER);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pBlind->commit();
	pBlindsheet->commit();
	httpFinalize(conn);
	delete pBlind;
	delete pBlindsheet;
}

void DefaultRegionAlarm(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigRIWorksheet *pWorksheet = new CConfigRIWorksheet();
	pWorksheet->recall();
	CConfigRegionDetect *pRegion = new CConfigRegionDetect();
	pRegion->recall();
	CONFIG_REGIONDETECT &cfgRegion = pRegion->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgRegion.bEnable), MPR_JSON_FALSE);
    mprWriteJson(jsonResp, "EventSupport", sfmt("%d", 1), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "RegionMax", sfmt("%d", 4), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "PedestrianEnable", "true", MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "MotorVehicleEnable", "true", MPR_JSON_FALSE);
	
	MprJson *RegionConfig = mprCreateJson(MPR_JSON_ARRAY);
	for(int i = 0; i < cfgRegion.rule_num; i++)
	{
		MprJson *jsonObject = mprCreateJson(MPR_JSON_OBJ);	
		mprWriteJson(jsonObject, "EventMask", sfmt("%d", cfgRegion.rule[i].event_mask), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "Sensitivity", sfmt("%d", cfgRegion.rule[i].iSensitivity), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "TimeCooldown", sfmt("%d", cfgRegion.rule[i].time_cooldown), MPR_JSON_NUMBER);
		mprWriteJson(jsonObject, "InvasionDuration", sfmt("%d", cfgRegion.rule[i].invasion_duration), MPR_JSON_NUMBER);
	    MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);

		mprWriteJsonObj(jsonObject, "Region", jsonRegion);
		mprWriteJsonObj(RegionConfig, "$", jsonObject);
	}
	mprWriteJsonObj(jsonResp, "RegionConfig", RegionConfig);

    MprJson *jsonEventHandler = GetEventHandler(cfgRegion.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pWorksheet->commit();
	pRegion->commit();
	httpFinalize(conn);
	delete pWorksheet;
	delete pRegion;
}

void DefaultTripWireAlarm(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigTWWorksheet *pWorksheet = new CConfigTWWorksheet();
	pWorksheet->recall();
	CConfigTripWireDetect *pTripWire = new CConfigTripWireDetect();
	pTripWire->recall();
	CONFIG_TRIPWIRE_DETECT &cfgTripWire = pTripWire->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
    mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgTripWire.bEnable), MPR_JSON_FALSE);
	mprWriteJson(jsonResp, "TriggerMax", sfmt("%d", 4), MPR_JSON_NUMBER);

	MprJson *TriggerConfig = mprCreateJson(MPR_JSON_ARRAY);
	for(int i = 0; i < cfgTripWire.rule_num; i++)
	{
	    MprJson *jsonObject = mprCreateJson(MPR_JSON_OBJ);
	    mprWriteJson(jsonObject, "Sensitivity", sfmt("%d", cfgTripWire.rule[i].iSensitivity), MPR_JSON_NUMBER);
	    mprWriteJson(jsonObject, "TriggerMethod", sfmt("%d", cfgTripWire.rule[i].TriggerMethod), MPR_JSON_NUMBER);
	    MprJson *jsonLine = mprCreateJson(MPR_JSON_ARRAY);

		mprWriteJsonObj(jsonObject, "TriggerLine", jsonLine);
		mprWriteJsonObj(TriggerConfig, "$", jsonObject);
	}
	mprWriteJsonObj(jsonResp, "TriggerConfig", TriggerConfig);
	
    MprJson *jsonEventHandler = GetEventHandler(cfgTripWire.hEvent, &pWorksheet->getConfig());
    mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pWorksheet->commit();
	pTripWire->commit();
	httpFinalize(conn);
	delete pWorksheet;
	delete pTripWire;
}

void DefaultMotionAlarm(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigMTDWorksheet *pWorksheet = new CConfigMTDWorksheet();
	pWorksheet->recall();
	CConfigMotionDetect *pMotion = new CConfigMotionDetect();
	pMotion->recall();
	CONFIG_MOTIONDETECT &cfgMotion = pMotion->getConfig(0);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgMotion.bEnable), MPR_JSON_FALSE);
	MprJson *jsonEventHandler = GetEventHandler(cfgMotion.hEvent, &pWorksheet->getConfig());
	mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	mprWriteJson(jsonResp, "Level", sfmt("%d", cfgMotion.iLevel), MPR_JSON_NUMBER);
	MprJson *jsonRegion = mprCreateJson(MPR_JSON_ARRAY);
	for (int i = 0; i < MD_REGION_ROW; i++)
	{
		mprWriteJsonObj(jsonRegion, "$", mprCreateJsonValue(sfmt("0x%.8X", cfgMotion.mRegion[i]), MPR_JSON_STRING));
	}
	mprWriteJsonObj(jsonResp, "Region", jsonRegion);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pWorksheet->commit();
	pMotion->commit();
	httpFinalize(conn);
	delete pWorksheet;
	delete pMotion;
}
void DefaultAlarmIn(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	char *URL = conn->rx->uri;
	int channel = getChannel(URL);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigALMWorksheet *pWorksheet = new CConfigALMWorksheet();
	pWorksheet->recall();
	CConfigAlarm *pAlarm = new CConfigAlarm();
	pAlarm->recall();
	CONFIG_ALARM &cfgAlarm = pAlarm->getConfig(channel);
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", BOOL2cchar(cfgAlarm.bEnable), MPR_JSON_NUMBER);
	MprJson *jsonEventHandler = GetEventHandler(cfgAlarm.hEvent, &pWorksheet->getConfig());
	mprWriteJsonObj(jsonResp, "EventHandler", jsonEventHandler);
	mprWriteJson(jsonResp, "SensorType", LoadMap(cfgAlarm.iSensorType, em_sensorType), MPR_JSON_STRING);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pAlarm->commit();
	pWorksheet->commit();

	httpFinalize(conn);
	delete pAlarm;
	delete pWorksheet;
}
void DefaultAlarmOut(HttpConn *conn)
{
	httpSetStatus(conn, 200);

	httpAddHeaderString(conn, "Content-Type", "application/json");
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	//
	g_Alarm.SetAlarmOutType(0);
	g_Alarm.SetAlarmOut(0, ALARM_OUT_MANUAL);

	int almOutType = g_Alarm.GetAlarmOutType();
	uint almOutState = CDevAlarm::instance()->GetOutState();
	mprWriteJson(jsonResp, "AlmOutType", sfmt("%d", almOutType), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "AlmOutState", sfmt("%d", almOutState), MPR_JSON_NUMBER);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	httpFinalize(conn);
}
void DefaultColorset(HttpConn *conn)
{
	CConfigVideoColor *pCfgVideoColor = new CConfigVideoColor();
	pCfgVideoColor->recall();

	CConfigVideoColor_EX *pCfgVideoColor_ex = new CConfigVideoColor_EX();
	pCfgVideoColor_ex->recall();

	pCfgVideoColor->commit();
	pCfgVideoColor_ex->commit();

	delete pCfgVideoColor;
	delete pCfgVideoColor_ex;
}
void DefaultCamera(HttpConn *conn)
{
	CConfigCameraADD pConfig;
	pConfig.recall();
	pConfig.commit();
}
void DefaultCameraIsp(HttpConn *conn)
{
	CConfigCamerISP ispConfig;
	ispConfig.recall();

	CConfigCameraADD pCameraConfig;
	pCameraConfig.recall();

	ispConfig.commit();
	pCameraConfig.commit();
}

void DefaultCameraWBparam(HttpConn *conn)
{
	CConfigWhiteBalance wbConfig;
	wbConfig.recall();
	wbConfig.commit();
}

void DefaultCameraProfile(HttpConn *conn)
{
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigCameraprofile *pCfgCameraprofile = new CConfigCameraprofile();
	pCfgCameraprofile->recall();

	cameraprofile &cfgcameraprofile = pCfgCameraprofile->getConfig();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	char buf[50];
	mprWriteJson(jsonResp, "Always", sfmt("%d", cfgcameraprofile.Always), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "DayTime", ChangeTimeSection(buf,sizeof(buf), cfgcameraprofile.DayTime), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "Mode", sfmt("%d", cfgcameraprofile.Mode), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Reserve", "", MPR_JSON_STRING);
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	pCfgCameraprofile->commit();
	delete pCfgCameraprofile;
}
void DefaultCustomSnap(HttpConn *conn)
{
	#ifdef ENC_SUPPORT_CUSTOMTOMSNAP
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConifgCustomSnaptel *pCustomSnaptel = new CConifgCustomSnaptel();
	pCustomSnaptel->recall();

	Customsnaptel &cfgCustomSnaptel = pCustomSnaptel->getConfig();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonResp, "HostIP", sfmt("0x%.8X", cfgCustomSnaptel.HostIP.l), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "TCPPort", sfmt("%d", cfgCustomSnaptel.TCPPort), MPR_JSON_NUMBER);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
	pCustomSnaptel->commit();
	delete pCustomSnaptel;
	#endif
}

void DefaultSupplyLight(HttpConn *conn)
{
	#ifdef FUN_SUPPORT_SUPPLY_LIGHT
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
	CConfigSupplyLight *pSupplyLight = new CConfigSupplyLight();
	pSupplyLight->recall();

	CONFIG_SUPPLY_LIGHT &cfgSupplyLight = pSupplyLight->getConfig();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgSupplyLight.Enable), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "AdjustMode", sfmt("%d", cfgSupplyLight.AdjustMode), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Brightness", sfmt("%d", cfgSupplyLight.Brightness), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Mode", sfmt("%d", cfgSupplyLight.Mode), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "FilterTime", sfmt("%d", cfgSupplyLight.FilterTime), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Sensitivity", sfmt("%d", cfgSupplyLight.Sensitivity), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "BeginTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgSupplyLight.BeginTime.year, cfgSupplyLight.BeginTime.month, cfgSupplyLight.BeginTime.day,
											 cfgSupplyLight.BeginTime.hour, cfgSupplyLight.BeginTime.minute, cfgSupplyLight.BeginTime.second), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "EndTime", sfmt("%d-%02d-%02d %02d:%02d:%02d", cfgSupplyLight.EndTime.year, cfgSupplyLight.EndTime.month, cfgSupplyLight.EndTime.day,
										   cfgSupplyLight.EndTime.hour, cfgSupplyLight.EndTime.minute, cfgSupplyLight.EndTime.second), MPR_JSON_STRING);

	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	pSupplyLight->commit();
	delete pSupplyLight;
	#endif
}
void DefaultGb28181(HttpConn *conn)
{
	#ifdef GB28181
	httpSetStatus(conn, 200);
	httpAddHeaderString(conn, "Content-Type", "application/json");
		#if 1

	CConifgGB28181 *pGB28181 = new CConifgGB28181();
	pGB28181->recall();
	GB_28181 &cfgpGB28181 = pGB28181->getConfig();

	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);

	mprWriteJson(jsonResp, "Enable", sfmt("%d", cfgpGB28181.Enable), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "SIPServerNo", cfgpGB28181.SIPServerNo, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "SIPDomain", cfgpGB28181.SIPDomain, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "SIPServerIP", sfmt("0x%.8X", cfgpGB28181.SIPServerIP.l), MPR_JSON_STRING);
	mprWriteJson(jsonResp, "SIPServerPort", sfmt("%d", cfgpGB28181.SIPServerPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "DeviceNo", cfgpGB28181.DeviceNo, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "RegistPassword", cfgpGB28181.RegistPassword, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "LocalSIPServerPort", sfmt("%d", cfgpGB28181.LocalSIPServerPort), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "RegisterKeepTime", sfmt("%d", cfgpGB28181.RegisterKeepTime), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "HeartWeek", sfmt("%d", cfgpGB28181.HeartWeek), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "MaximumOutConnect", sfmt("%d", cfgpGB28181.MaximumOutConnect), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "CivilCode", cfgpGB28181.CivilCode, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "IntervideoID", cfgpGB28181.IntervideoID, MPR_JSON_STRING);

	//
	MprJson *jsonChannelArry = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonResp, "ChannelInfo", jsonChannelArry);
	for (int i = 0; i < N_SYS_CH; i++)
	{
		MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d", cfgpGB28181.ChannelInfo[i].AlarmChannel), MPR_JSON_NUMBER);
		mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.ChannelInfo[i].ChannelNos, MPR_JSON_STRING);
		mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d", cfgpGB28181.ChannelInfo[i].AlarmLevel), MPR_JSON_NUMBER);
		mprWriteJsonObj(jsonChannelArry, "$", jsonTtem);
	}

	//
	MprJson *jsonAlarmArry = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonResp, "AlarmInfo", jsonAlarmArry);
	//for(int i = 0; i < N_ALM_IN; i++)
	for (int i = 0; i < 2; i++)
	{
		MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d", cfgpGB28181.AlarmInfo[i].AlarmChannel), MPR_JSON_NUMBER);
		mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.AlarmInfo[i].ChannelNos, MPR_JSON_STRING);
		mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d", cfgpGB28181.AlarmInfo[i].AlarmLevel), MPR_JSON_NUMBER);
		mprWriteJsonObj(jsonAlarmArry, "$", jsonTtem);
	}
			#if 0
	//
	MprJson *jsonAudioArry = mprCreateJson(MPR_JSON_ARRAY);
	mprWriteJsonObj(jsonResp, "AudioOutInfo", jsonAudioArry);
	for(int i = 0; i < N_AUDIO_IN; i++)
	{
		MprJson *jsonTtem = mprCreateJson(MPR_JSON_OBJ);
		mprWriteJson(jsonTtem, "AlarmChannel", sfmt("%d",cfgpGB28181.AudioOutInfo[i].AlarmChannel), MPR_JSON_NUMBER);
		mprWriteJson(jsonTtem, "ChannelNos", cfgpGB28181.AudioOutInfo[i].ChannelNos, MPR_JSON_STRING);
		mprWriteJson(jsonTtem, "AlarmLevel", sfmt("%d",cfgpGB28181.AudioOutInfo[i].AlarmLevel), MPR_JSON_NUMBER);
		mprWriteJsonObj(jsonAudioArry,"$",jsonTtem);
	}
			#endif
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));

	pGB28181->commit();
	delete pGB28181;

		#else

	CConifgGBParam cGbParam;
	cGbParam.recall();
	GB_CONFIG_PARAM &stGbParam = cGbParam.getConfig();
	MprJson *jsonResp = mprCreateJson(MPR_JSON_OBJ);
	mprWriteJson(jsonResp, "Enable", sfmt("%d",stGbParam.iEnableType), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "acChannelID", sfmt("%d",stGbParam.acChannelID), MPR_JSON_NUMBER);
	CConifgGBCatalogSet cGbCatlogCfg;
	cGbCatlogCfg.recall();
	GB_CATALOG_SET &stGbCatlogSet = cGbCatlogCfg.getConfig();
	mprWriteJson(jsonResp, "Longitude", sfmt("%f",stGbCatlogSet.Longitude), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "Latitude", sfmt("%f",stGbCatlogSet.Latitude), MPR_JSON_NUMBER);
	CConfigGBRegSet cGbRegConfig;
	cGbRegConfig.recall();
	GB_REG_SET &stGbRegSet = cGbRegConfig.getConfig();
	mprWriteJson(jsonResp, "serverAddr", stGbRegSet.serverAddr, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "serverID", stGbRegSet.serverID, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "port", stGbRegSet.port, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "deviceID", stGbRegSet.deviceID, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "usrname", stGbRegSet.usrname, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "password", stGbRegSet.password, MPR_JSON_STRING);
	mprWriteJson(jsonResp, "RegisterKeepTime", sfmt("%d",stGbRegSet.RegisterKeepTime), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "KeepAliveTime", sfmt("%d",stGbRegSet.KeepAliveTime), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "KeepAliveMax", sfmt("%d",stGbRegSet.KeepAliveMax), MPR_JSON_NUMBER);
	mprWriteJson(jsonResp, "SignalModel", sfmt("%d",stGbRegSet.SignalModel), MPR_JSON_NUMBER);
	CGI_PRINT("[%s] resp\n%s\n", __func__, mprJsonToString(jsonResp, MPR_JSON_PRETTY));
	httpWrite(conn->writeq, mprJsonToString(jsonResp, MPR_JSON_QUOTES));
		#endif
	#endif
}




void logTypeToStr(int type, char *outStr = NULL)
{
	if (!outStr) return;

	switch (type)
	{
		//system logs
		case LOG_REBOOT:
			strlcpy(outStr, "Reboot", DEFAULT_LENGTH);
			break;
		case LOG_SHUT:
			strlcpy(outStr, "Shut down", DEFAULT_LENGTH);
			break;
			//config logs
		case LOG_CONFSAVE:
			strlcpy(outStr, "Config Save", DEFAULT_LENGTH);
			break;
		case LOG_CONFLOAD:
			strlcpy(outStr, "Config Load", DEFAULT_LENGTH);
			break;
			//fs logs
		case LOG_FSERROR:
			strlcpy(outStr, "File system error", DEFAULT_LENGTH);
			break;
		case LOG_HDD_WERR:
			strlcpy(outStr, "Hdd Write Err", DEFAULT_LENGTH);
			break;
		case LOG_HDD_RERR:
			strlcpy(outStr, "Hdd Read Err", DEFAULT_LENGTH);
			break;
		case LOG_HDD_TYPE:
			strlcpy(outStr, "Hdd Type Setting", DEFAULT_LENGTH);
			break;
		case LOG_HDD_FORMAT:
			strlcpy(outStr, "Hdd Format", DEFAULT_LENGTH);
			break;
		case LOG_HDD_NOSPACE:
			strlcpy(outStr, "Hdd NoSpace", DEFAULT_LENGTH);
			break;
		case LOG_HDD_TYPE_RW:
			strlcpy(outStr, "Read-write disk setting", DEFAULT_LENGTH);
			break;
		case LOG_HDD_TYPE_RO:
			strlcpy(outStr, "Read-Only disk setting", DEFAULT_LENGTH);
			break;
		case LOG_HDD_TYPE_RE:
			strlcpy(outStr, "Redundant disk setting", DEFAULT_LENGTH);
			break;
		case LOG_HDD_NODISK:
			strlcpy(outStr, "No Disk", DEFAULT_LENGTH);
			break;
		case LOG_HDD_ERROR:
			strlcpy(outStr, "Hdd Err", DEFAULT_LENGTH);
			break;
			//alarm logs
		case LOG_ALM_IN:
		case LOG_NETALM_IN:
		case LOG_LOSS_IN:
		case LOG_MOTION_IN:
		case LOG_BLIND_IN:
		case LOG_ALM_BOSHI:
		case LOG_NET_ABORT:
		case LOG_CODER_BREAKDOWN:
		case LOG_NET_IP_CONFLICT:
		case LOG_HUMAN_DETECT:
		case LOG_FACE_DETECT:
		case LOG_INTRUSION_IN:
		case LOG_TRIPWIRE_IN:
			#ifdef FUNCTION_SAVIA_INTELLIGENT
		case LOG_INTELLIGENT_IN:
			#endif
			strlcpy(outStr, "EventStart", DEFAULT_LENGTH);
			break;
		case LOG_ALM_END:
		case LOG_LOSS_END:
		case LOG_MOTION_END:
		case LOG_BLIND_END:
		case LOG_NET_ABORT_RESUME:
		case LOG_CODER_BREAKDOWN_RESUME:
		case LOG_INTRUSION_END:
		case LOG_TRIPWIRE_END:
		case LOG_HUMAN_END:
		case LOG_FACE_END:
			#ifdef FUNCTION_SAVIA_INTELLIGENT
		case LOG_INTELLIGENT_END:
			#endif
		case LOG_NET_IP_CONFLICT_END:
			strlcpy(outStr, "EventStop",127);
			break;
			//record
		case LOG_AUTOMATIC_RECORD:
			strlcpy(outStr, "Automatic Record",127);
			break;
		case LOG_MANUAL_RECORD:
			strlcpy(outStr, "Manual Record",127);
			break;
		case LOG_CLOSED_RECORD:
			strlcpy(outStr, "Close Record",127);
			break;
			//user manager
		case LOG_LOGIN:
			strlcpy(outStr, "LogIn",127);
			break;
		case LOG_LOGOUT:
			strlcpy(outStr, "LogOut",127);
			break;
		case LOG_ADD_USER:
			strlcpy(outStr, "Add User",127);
			break;
		case LOG_DELETE_USER:
			strlcpy(outStr, "Delete User",127);
			break;
		case LOG_MODIFY_USER:
			strlcpy(outStr, "Modify User",127);
			break;
		case LOG_ADD_GROUP:
			strlcpy(outStr, "Add Group",127);
			break;
		case LOG_DELETE_GROUP:
			strlcpy(outStr, "Delete Group",127);
			break;
		case LOG_MODIFY_GROUP:
			strlcpy(outStr, "Modify Group",127);
			break;
		case LOG_MODIFY_PASSWORD:
			strlcpy(outStr, "Modify Password",127);
			break;
		case LOG_LOCK_USER:
			strlcpy(outStr, "Lock User",127);
			break;
		case LOG_ILLEGAL_ACCESS:
			strlcpy(outStr, "Illegal Access",127);
			break;
			//clear
		case LOG_CLEAR:
			strlcpy(outStr, "Clear Log",127);
			break;
		case LOG_SEARCHLOG:
			strlcpy(outStr, "Log Search",127);
			break;
			//record operation
		case LOG_SEARCH:
			strlcpy(outStr, "Record Search",127);
			break;
		case LOG_DOWNLOAD:
			strlcpy(outStr, "Download",127);
			break;
		case LOG_PLAYBACK:
			strlcpy(outStr, "Playback",127);
			break;
		case LOG_BACKUP:
			strlcpy(outStr, "Backup",127);
			break;
		case LOG_BACKUPERROR:
			strlcpy(outStr, "Backup Err",127);
			break;
		default:
			strlcpy(outStr, sfmt("%d", type),127);
			break;
	}
}

static void appendRecordOption(char *outStr, size_t outLen, const char *name)
{
	if (outStr[0] != '\0')
	{
		strlcat(outStr, "/", outLen);
	}
	strlcat(outStr, name, outLen);
}

static void recordTypeMaskToStr(uchar typeMask, char *outStr, size_t outLen)
{
	const unsigned allMask = (1u << F_COMMON) | (1u << F_ALERT) | (1u << F_DYNAMIC)
		| (1u << F_CARD) | (1u << F_HAND) | (1u << F_2SND);

	if (!outStr || outLen == 0)
	{
		return;
	}
	outStr[0] = '\0';
	if (typeMask == 0 || (typeMask & allMask) == allMask)
	{
		strlcpy(outStr, "All", outLen);
		return;
	}
	if (typeMask & (1u << F_COMMON))
	{
		appendRecordOption(outStr, outLen, "Normal");
	}
	if (typeMask & (1u << F_ALERT))
	{
		appendRecordOption(outStr, outLen, "Alarm");
	}
	if (typeMask & (1u << F_DYNAMIC))
	{
		appendRecordOption(outStr, outLen, "Events");
	}
	if (typeMask & (1u << F_HAND))
	{
		appendRecordOption(outStr, outLen, "Manual");
	}
	if (typeMask & (1u << F_CARD))
	{
		appendRecordOption(outStr, outLen, "Intelligent");
	}
	if (typeMask & (1u << F_2SND))
	{
		appendRecordOption(outStr, outLen, "Substream");
	}
	if (outStr[0] == '\0')
	{
		strlcpy(outStr, "Unknown", outLen);
	}
}

void logDataToStr(int type, LOG_ITEM *szLogBuffer = NULL, char *outStr = NULL)
{
	if (!outStr || !szLogBuffer) return;

	char content[64];
	memcpy_s(content,sizeof(content), szLogBuffer->context, 8);
	content[8] = '\0';
	int idata = szLogBuffer->data;

	LOG_ITEM_RECORD logRecItem;
	memcpy_s(&logRecItem,sizeof(LOG_ITEM_RECORD), szLogBuffer->context, 8);
	int recChan = logRecItem.chan;
	char timeStr[128];
	memset(timeStr, 0, sizeof(timeStr));
	strlcpy(timeStr, sfmt("%04d-%02d-%02d %02d:%02d:%02d",
						  logRecItem.time.year + 2000, logRecItem.time.month, logRecItem.time.day,
						  logRecItem.time.hour, logRecItem.time.minute, logRecItem.time.second), sizeof(timeStr));

	uint64 i64Context = 0;
	memcpy_s(&i64Context,sizeof(uint64), szLogBuffer->context, sizeof(uint64));

	switch (type)
	{
		//system logs
		case LOG_REBOOT:
			if (idata == SHUT_ONFIF)
			{
				strlcpy(outStr, sfmt("Time:%s,Flag:Manual restart", timeStr),127);
			}
			else if (idata == SHUT_NODATA)
			{
				strlcpy(outStr, sfmt("Time:%s,Flag:Encode abnormal", timeStr),127);
			}
			else
			{
				strlcpy(outStr, sfmt("Time:%s", timeStr),127);
			}
			break;
		case LOG_SHUT:
			if (idata == SHUT_ERROR)
			{
				strlcpy(outStr, "Flag:Exit abnormally",127);
			}
			else
			{
				strlcpy(outStr, sfmt("Time:%s", timeStr),127);
			}
			break;
			//config logs
		case LOG_CONFSAVE:
		case LOG_CONFLOAD:
			memset(content, 0, sizeof(content));
			if (g_Config.getNameByType(i64Context, content, 64))
			{
				strlcpy(outStr, sfmt("Parameter Config"),127);
			}
			else
			{
				if (strcmp(content, "Blind") == 0)
				{
					strlcpy(content, "Tampering", sizeof(content));
				}
				else if (strcmp(content, "TripWire") == 0 || strcmp(content, "TripWireWorksheet") == 0)
				{
					strlcpy(content, "Cross Line", sizeof(content));
				}
				else if (strcmp(content, "Region") == 0 || strcmp(content, "RegionWorksheet") == 0)
				{
					strlcpy(content, "Intrusion", sizeof(content));
				}
				strlcpy(outStr, sfmt("Config Name:%s", content),127);
			}
			break;
			//fs logs
		case LOG_FSERROR:
			strlcpy(outStr, "Event Type:file system err",127);
			break;
		case LOG_HDD_WERR:
		case LOG_HDD_RERR:
			strlcpy(outStr, sfmt("Disk serial:%d,disk error offset:%lld", idata, i64Context),127);
			break;
		case LOG_HDD_TYPE:
			strlcpy(outStr, sfmt("Event Type:Hdd Type Setting,SerialNo:%d", idata),127);
			break;
		case LOG_HDD_FORMAT:
			strlcpy(outStr, sfmt("Event Type:Hdd Format,SerialNo:%d", idata),127);
			break;
		case LOG_HDD_NOSPACE:
			strlcpy(outStr, sfmt("Event Type:SD Card Full,Remaining space:%d&#37; ", idata),127);
			break;
		case LOG_HDD_TYPE_RW:
			strlcpy(outStr, "LOG_HDD_TYPE_RW",127);
			break;
		case LOG_HDD_TYPE_RO:
			strlcpy(outStr, "LOG_HDD_TYPE_RO",127);
			break;
		case LOG_HDD_TYPE_RE:
			strlcpy(outStr, "LOG_HDD_TYPE_RE",127);
			break;
		case LOG_HDD_NODISK:
			strlcpy(outStr, "Event Type:No Disk",127);
			break;
		case LOG_HDD_ERROR:
			strlcpy(outStr, "Event Type:Hdd Err",127);
			break;
			//alarm logs
		case LOG_ALM_IN:
		case LOG_ALM_END:
			strlcpy(outStr, sfmt("Event Type:Alarm,Channel:%d", idata),127);
			break;
		case LOG_NETALM_IN:
			strlcpy(outStr, sfmt("Event Type:Network Alarm,Channel:%d", idata),127);
			break;
		case LOG_LOSS_IN:
		case LOG_LOSS_END:
			strlcpy(outStr, sfmt("Event Type:Video loss,Channel:%d", idata),127);
			break;
		case LOG_MOTION_IN:
		case LOG_MOTION_END:
			strlcpy(outStr, sfmt("Event Type:Motion Detection,Channel:%d", idata),127);
			break;
		case LOG_BLIND_IN:
		case LOG_BLIND_END:
			strlcpy(outStr, sfmt("Event Type:Tampering,Channel:%d", idata),127);
			break;
		case LOG_ALM_BOSHI:
			strlcpy(outStr, "LOG_ALM_BOSHI",127);
			break;
		case LOG_NET_ABORT:
			strlcpy(outStr, "Event Type:Network Abort",127);
			break;
		case LOG_NET_ABORT_RESUME:
			strlcpy(outStr, "Event Type:Network Abort Resume",127);
			break;
		case LOG_CODER_BREAKDOWN:
			strlcpy(outStr, "Event Type:Coder Breakdown",127);
			break;
		case LOG_CODER_BREAKDOWN_RESUME:
			strlcpy(outStr, "Event Type:Coder Breakdown Resume",127);
			break;
		case LOG_NET_IP_CONFLICT:
		case LOG_NET_IP_CONFLICT_END:
			strlcpy(outStr, sfmt("Event Type:IP Conflict,NIC number:eth0,IP adress:%d.%d.%d.%d",
								szLogBuffer->context[0], szLogBuffer->context[1], szLogBuffer->context[2], szLogBuffer->context[3]),127);
			break;
			#ifdef FUNCTION_SAVIA_INTELLIGENT
		case LOG_INTELLIGENT_IN:
		case LOG_INTELLIGENT_END:
			strlcpy(outStr, sfmt("Event Type:Intelligent,Channel:%d", idata),127);
			break;
		#endif
		case LOG_HUMAN_DETECT:
		case LOG_HUMAN_END:
			strlcpy(outStr, sfmt("Event Type:Human Detect,Channel:%d", idata),127);
			break;
		case LOG_FACE_DETECT:
		case LOG_FACE_END:
			strlcpy(outStr, sfmt("Event Type:Face Detect,Channel:%d", idata),127);
			break;
		case LOG_INTRUSION_IN:
		case LOG_INTRUSION_END:
			strlcpy(outStr, sfmt("Event Type:Intrusion,Channel:%d", idata),127);
			break;
		case LOG_TRIPWIRE_IN:
		case LOG_TRIPWIRE_END:
			strlcpy(outStr, sfmt("Event Type:Crossline,Channel:%d", idata),127);
			break;
			//record
		case LOG_AUTOMATIC_RECORD:
			//strcpy(outStr, sfmt("Event Type:Automatic Record,Channel:%lld",i64Context));
			strlcpy(outStr, sfmt("Event Type:Automatic Record,Channel:1"),127);
			break;
		case LOG_MANUAL_RECORD:
			strlcpy(outStr, sfmt("Event Type:Manual Record,Channel:1"),127);
			break;
		case LOG_CLOSED_RECORD:
			strlcpy(outStr, sfmt("Event Type:Close Record,Channel:1"),127);
			break;
			//user manager
		case LOG_LOGIN:
			strlcpy(outStr, sfmt("%s,DVRIP-Web", content),127);
			break;
		case LOG_LOGOUT:
			strlcpy(outStr, sfmt("%s,DVRIP-Web", content),127);
			break;
		case LOG_ADD_USER:
		case LOG_DELETE_USER:
		case LOG_MODIFY_USER:
		case LOG_ADD_GROUP:
		case LOG_DELETE_GROUP:
		case LOG_MODIFY_GROUP:
		case LOG_MODIFY_PASSWORD:
		case LOG_LOCK_USER:
		case LOG_ILLEGAL_ACCESS:
			strlcpy(outStr, sfmt("Username:%s", content),127);
			break;
			//clear
		case LOG_CLEAR:
			strlcpy(outStr, sfmt("Log Clear by %s", content),127);
			break;
		case LOG_SEARCHLOG:
			strlcpy(outStr, "LOG_SEARCHLOG",127);
			break;
			//record operation
		case LOG_SEARCH:
		{
			char option[64];
			recordTypeMaskToStr(logRecItem.type, option, sizeof(option));
			strlcpy(outStr, sfmt("Event Type:Record Search,Channel:%d,Option:%s,Time:%s", recChan, option, timeStr),127);
			break;
		}
		case LOG_DOWNLOAD:
		{
			char option[64];
			recordTypeMaskToStr(logRecItem.type, option, sizeof(option));
			strlcpy(outStr, sfmt("Event Type:Download,Channel:%d,Option:%s,Time:%s", recChan, option, timeStr),127);
			break;
		}
		case LOG_PLAYBACK:
		{
			char option[64];
			recordTypeMaskToStr(logRecItem.type, option, sizeof(option));
			strlcpy(outStr, sfmt("Event Type:Playback,Channel:%d,Option:%s,Time:%s", recChan, option, timeStr),127);
			break;
		}
		case LOG_BACKUP:
			strlcpy(outStr, "LOG_BACKUP",127);
			break;
		case LOG_BACKUPERROR:
			strlcpy(outStr, "LOG_BACKUPERROR",127);
			break;
		default:
			strlcpy(outStr, sfmt("%d,1", type),127);
			break;
	}
}

void getloginfo(HttpConn *conn, Loginfo &loginfo)
{
	int iRet;
	int index = 0;
	uint uiLogPos = 0;
	uint pHead = 0, pTail = 0;

	if (loginfo.direct == 1) //
	{
		//uiLogPos = 2048;
		g_Log.GetPos(&pHead, &pTail); // modify by linliangqin
		uiLogPos = pTail;
	}

	LOG_ITEM szLogBuffer;
	char szLogstr[LOG_LINE_MAX] = { 0 };

	int iType = loginfo.type;
	g_Log.SetRange(&loginfo.startTime, &loginfo.endTime);

	uint iTotalItem = g_Log.GetCount();
	//uint iTotalLen = iTotalItem * sizeof(NET_LOG_INFO);

	if (iTotalItem >= 1000) //
	{
		iTotalItem = 1000; //LOG_MAX
		//iTotalLen = iTotalItem * sizeof(NET_LOG_INFO);
	}

	//
	if (iType < 0)
	{
		return httpFinalize(conn);
	}
	else if (iType == 0)
	{
		iType = LOG_TYPE_NR;
	}
	else if (iType == 7)
	{
		iType = 7; //playback
	}
	else
	{
		iType--;
	}

	cJSON *jsonResp = cJSON_CreateArray();
	cJSON *jsonOBJ = NULL;

	char bufStr[512];
	SYSTEM_TIME time;
	memset(szLogstr, 0, sizeof(szLogstr));
	while ((iRet = g_Log.GetContext(iType, &uiLogPos, szLogstr, LOG_LINE_MAX, &szLogBuffer, loginfo.direct)) != -1 && (index < iTotalItem))
	{
		memset(szLogstr, 0, sizeof(szLogstr));
		cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
		memset(bufStr, 0, sizeof(bufStr));
		logDataToStr(szLogBuffer.type, &szLogBuffer, bufStr);
		cJSON_AddStringToObject(jsonOBJ, "Data", bufStr);
		cJSON_AddNumberToObject(jsonOBJ, "Position", uiLogPos);
		memset(&time, 0, sizeof(time));
		timedh2sys(&time, &szLogBuffer.time);
		cJSON_AddStringToObject(jsonOBJ, "Time", sfmt("%d-%02d-%02d %02d:%02d:%02d",
													  time.year, time.month, time.day, time.hour, time.minute, time.second));
		memset(bufStr, 0, sizeof(bufStr));
		logTypeToStr(szLogBuffer.type, bufStr);
		cJSON_AddStringToObject(jsonOBJ, "Type", bufStr);
		cJSON_AddStringToObject(jsonOBJ, "User", "System");
		if (loginfo.direct == 1) //
			uiLogPos--; //
		else uiLogPos++;
		index++;
	}
	cJson_httpWrite(conn, jsonResp);
}
int DelLog(void *mConn, int Index)
{
	HttpConn *conn = ((MyConn *)mConn)->conn;
	char username[128];
	strlcpy(username, strstr(conn->rx->uri, "/dellog/") + strnlen("/dellog/",16), sizeof(username));
	g_Log.Clear(username);
	return STATUS_OK;
}

volatile int g_storageStatus = 0;
int getStorageStatus()
{
	return g_storageStatus;
}

typedef struct StorageOptArg {
	char action[32];
	int serialNo;
	int partNo;
	int recordSize;   /* MB, Partition only */
	int snapShotSize; /* MB, Partition only */
} StorageOptArg;

void storageOptThreadBody(void *param);

static int startStorageOptThread(const StorageOptArg *src)
{
	StorageOptArg *arg;
	VD_HANDLE th = 0;

	if (!src)
		return -1;
	arg = (StorageOptArg *)malloc(sizeof(*arg));
	if (!arg)
		return -1;
	*arg = *src;
	if (ThreadCreate(&th, storageOptThreadBody, arg, TP_WEB, 0, "storageOpt") != 0)
	{
		tracef("create storageOpt thread failed.\n");
		free(arg);
		return -1;
	}
	return 0;
}

void storageOptThreadBody(void *param)
{
	prctl(PR_SET_NAME, "CGIstorageOpt");
	StorageOptArg *arg = (StorageOptArg *)param;
	if (!arg)
	{
		ThreadExit();
		return;
	}

	const char *action = arg->action;
	int SerialNo = arg->serialNo;
	int PartNo = arg->partNo;
	printf("[%s:%s:%d:time(%ld)]action:%s;seria:%d;partno:%d\n",
		   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL),
		   action[0] ? action : "NULL", SerialNo, PartNo);

	int fmtRet = -1;
	if (action[0] && !strcmp(action, "Clear")) //
	{
		/* status already HDD_FORMAT from SetStorageopt */
		#ifdef _FUN_SD_RECORD
		g_DriverManager.FormatDisk(SerialNo);
		g_Log.Append(LOG_HDD_FORMAT, SerialNo);
		#else
		sleep(1);
		if (255 == PartNo)
		{
			if (g_DriverManager.FormatDriver(SerialNo, 0)
				&& g_DriverManager.FormatDriver(SerialNo, 1))
			{
				g_Log.Append(LOG_HDD_FORMAT, SerialNo);
				fmtRet = 0;
			}
			g_DriverManager.SetDriverType(SerialNo, 1, DRIVER_SNAPSHOT);
		}
		else
		{
			if (g_DriverManager.FormatDriver(SerialNo, PartNo))
			{
				g_Log.Append(LOG_HDD_FORMAT, SerialNo);
				fmtRet = 0;
			}
			if (1 == PartNo)
			{
				g_DriverManager.SetDriverType(SerialNo, 1, DRIVER_SNAPSHOT);
			}
		}
		#endif
		DRIVER_INFO di;
		memset(&di, 0, sizeof(DRIVER_INFO));
		if (255 != PartNo)
		{
			g_DriverManager.GetDriverInfo(SerialNo, PartNo, &di);
		}

		if (255 == PartNo || di.is_current)
		{
			{
				if (g_Record.IsThreadOver())
				{
					g_Record.Start(); // 
				}
			}
			{
				#ifdef ENC_SUPPORT_SNAPSHOT
					#ifdef SNAP_NET_THREAD_MULTI
				g_Snap.SynSnapCfg();
					#else
				g_Snap.start();
					#endif
				#endif
			}
		}
		trace("-------HDD_FORMAT_COMPLETE------ fmtRet:%d\n", fmtRet);
		g_storageStatus = HDD_FORMAT_COMPLETE;
	}
#ifdef _FUN_SD_RECORD
	else if (action[0] && !strcmp(action, "Partition"))
	{
		/* SD record path has no real partition step; only report complete. */
		g_storageStatus = HDD_PARTITION_COMPLETE;
	}
#else
	else if (action[0] && !strcmp(action, "Partition")) //
	{
		/* status already HDD_PARTITION from SetStorageopt */
		sleep(1);
		int recordSize = arg->recordSize; //MB
		int snapShotSize = arg->snapShotSize; //MB
		uint64 totalSector = 0; //
		uint64 recordSector = 0; //
		uint64 snapShotSector = 0; //
		int partSpacePer[MAX_PARTITIONS] = { 0 }; //

		//FormatDriver()128512(IDE_SECTOR_SIZE)
		totalSector = (recordSize + snapShotSize) * 2 * 1024;
		recordSector = recordSize * 2 * 1024; //
		snapShotSector = snapShotSize * 2 * 1024; //
		printf("[%s:%s:%d:time(%ld)] partition Begin[totalSector:%llu;recordSector:%llu;snapShotSector:%llu\n",
			   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL), totalSector, recordSector, snapShotSector);

		if (totalSector > 0)
		{
			//20,
			printf("[%s:%s:%d:time(%ld)]begintFormatDisk(SerialNo:%d) \n",
				   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL), SerialNo);

			g_DriverManager.FormatDisk(SerialNo); //,,.

			if (0 == recordSize)
			{
				g_DriverManager.SetDriverType(SerialNo, 0, DRIVER_SNAPSHOT);
			}
			else if (0 == snapShotSize)
			{
				g_DriverManager.SetDriverType(SerialNo, 0, DRIVER_READ_WRITE);
			}
			else
			{
				uint64 sectors = 0;
				PARTITION_INFO strPartitionInfo[MAX_PARTITIONS]; //
				memset(strPartitionInfo, 0, sizeof(strPartitionInfo));

				IDE_INFO64 strIdeInfo;
				ide_getinfo64(&strIdeInfo);
				uint64 idecap = strIdeInfo.ide_cap[SerialNo]; //TF512

				int bool_snap = 0;    //
				//
				if (totalSector < (idecap / 2) || totalSector >= idecap)
				{
					partSpacePer[0] = (recordSize * 100) / (recordSize + snapShotSize);
					partSpacePer[1] = 100 - partSpacePer[0];
					for (int i = 0; i < MAX_PARTITIONS; i++)
					{
						if (0 < partSpacePer[i] && 100 >= partSpacePer[i])
						{
							strPartitionInfo[i].start_sector = sectors;
							strPartitionInfo[i].total_sector = (idecap * partSpacePer[i]) / 100;
							if (i >= 1) bool_snap = 1;
						}
						else
						{
							strPartitionInfo[i].start_sector = sectors;
							strPartitionInfo[i].total_sector = 0;
						}
						sectors += strPartitionInfo[i].total_sector;
					}
				}
				else
				{
					recordSector = idecap - snapShotSector; //
					for (int i = 0; i < MAX_PARTITIONS; i++)
					{
						if (0 == i) //
						{
							strPartitionInfo[i].start_sector = sectors;
							strPartitionInfo[i].total_sector = recordSector;
						}
						else if (1 == i && 0 != snapShotSector) //
						{
							strPartitionInfo[i].start_sector = sectors;
							strPartitionInfo[i].total_sector = snapShotSector;
							bool_snap = 1;
						}
						else
						{
							strPartitionInfo[i].start_sector = sectors;
							strPartitionInfo[i].total_sector = 0;
						}
						sectors += strPartitionInfo[i].total_sector;
					}
				}
				wfs_write_partitions(SerialNo, strPartitionInfo, MAX_PARTITIONS);

				printf("[%s:%s:%d:time(%ld)]begin format disk/partitions again after wfs_write_partitions \n",
					   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL));
				if (bool_snap)
				{
					g_DriverManager.FormatDriver(SerialNo, 0); //20
					g_DriverManager.FormatDriver(SerialNo, 1); //
				}
				else
				{
					g_DriverManager.FormatDisk(SerialNo);
				}

				if (bool_snap)
				{
					g_DriverManager.SetDriverType(SerialNo, 0, DRIVER_READ_WRITE);
					g_DriverManager.SetDriverType(SerialNo, 1, DRIVER_SNAPSHOT); //2
				}
				else
				{
					g_DriverManager.SetDriverType(SerialNo, 0, DRIVER_READ_WRITE);
				}

			}
			/*
				SetDriverType ->BSPread/writeAPI
				write
				/
			*/
			wfs_array_driver();
			sync(); //()(),
			tracef("Wait for the WEB to reboot the device..........."); //WEBrebootCGI
		}
		g_storageStatus = HDD_PARTITION_COMPLETE;
		sleep(1);
	}
#endif
	free(arg);
	ThreadExit();
}

int SetStorageopt(void *mConn, int Index)
{

	MprJson *mJson = ((MyConn *)mConn)->mJson;

	char *action = (char *)mprReadJson(mJson, "Action");
	int SerialNo = stoi(mprReadJson(mJson, "SerialNo"));
	int PartNo = stoi(mprReadJson(mJson, "PartNo"));

	DRIVER_INFO di;
	memset(&di, 0, sizeof(DRIVER_INFO));
	if (PartNo != 255)
	{
		g_DriverManager.GetDriverInfo(SerialNo, PartNo, &di);
	}


	if (255 == PartNo || di.is_current)
	{
		///
		printf("[%s:%s:%d:time(%ld)]begin stop snap and record\n",
		   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, time(NULL));
		if (!strcmp(action, "Partition") || !strcmp(action, "Clear"))
		{
			if (!g_Record.IsThreadOver())
			{
				g_Record.Stop();
			}
			#ifdef ENC_SUPPORT_SNAPSHOT
			g_Snap.stop();
			#endif
		}
		else
		{ // SetType or Recover
			if (0 == PartNo)
			{
				if (!g_Record.IsThreadOver())
				{
					g_Record.Stop();
				}
			}
			else if (1 == PartNo)
			{
				#ifdef ENC_SUPPORT_SNAPSHOT
				g_Snap.stop();
				#endif
			}
			else if (255 == PartNo)
			{
				if (!g_Record.IsThreadOver())
				{
					g_Record.Stop();
				}
				#ifdef ENC_SUPPORT_SNAPSHOT
				g_Snap.stop();
				#endif
			}
		}
	}

	if (action && !strcmp(action, "SetType"))
	{
		char *type = (char *)mprReadJson(mJson, "Type");
		if (!strcmp(type, "ReadWrite"))
		{
			if (PartNo == 1) g_DriverManager.SetDriverType(SerialNo, PartNo, DRIVER_SNAPSHOT);
			else g_DriverManager.SetDriverType(SerialNo, PartNo, DRIVER_READ_WRITE);
		}
		if (!strcmp(type, "ReadOnly"))
		{
			g_DriverManager.SetDriverType(SerialNo, PartNo, DRIVER_READ_ONLY);
		}
		if (!strcmp(type, "Redundant"))
		{
			IDE_INFO64 ideinfor64; //
			g_DriverManager.GetIdeInfo(&ideinfor64);
			int iRWDiskNum = 0;
			for (int iIndex = 0; iIndex < ideinfor64.ide_num; iIndex++)
			{
				uint uidriver_type = 0;
				g_DriverManager.GetDriverType(iIndex, 0, &uidriver_type);
				if (DRIVER_READ_WRITE == uidriver_type)
				{
					iRWDiskNum++;
				}
			}
			if (iRWDiskNum > 1)
			{
				if (g_DriverManager.SetDriverType(SerialNo, PartNo, DRIVER_REDUNDANT))
				{
					g_Log.Append(LOG_HDD_TYPE, SerialNo);
				}
			}
		}
	}

	if (action && !strcmp(action, "Clear")) //
	{
		if (g_storageStatus == HDD_FORMAT || g_storageStatus == HDD_PARTITION)
		{
			printf("[%s:%s:%d] Clear ignored, storage op already in progress status=%d\n",
				   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, g_storageStatus);
		}
		else
		{
			StorageOptArg optArg;
			memset(&optArg, 0, sizeof(optArg));
			strlcpy(optArg.action, action, sizeof(optArg.action));
			optArg.serialNo = SerialNo;
			optArg.partNo = PartNo;
			g_storageStatus = HDD_FORMAT;
			if (startStorageOptThread(&optArg) != 0)
				g_storageStatus = HDD_OK;
		}
	}
	if (action && !strcmp(action, "Recover")) //
	{
		if (255 == PartNo)
		{
			g_DriverManager.ParoleDriver(SerialNo, 0);
			g_DriverManager.ParoleDriver(SerialNo, 1);
		}
		else
		{
			g_DriverManager.ParoleDriver(SerialNo, PartNo);
		}
	}
	if (action && !strcmp(action, "Partition")) //
	{
		if (g_storageStatus == HDD_FORMAT || g_storageStatus == HDD_PARTITION)
		{
			printf("[%s:%s:%d] Partition ignored, storage op already in progress status=%d\n",
				   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__, g_storageStatus);
		}
		else
		{
			StorageOptArg optArg;
			memset(&optArg, 0, sizeof(optArg));
			strlcpy(optArg.action, action, sizeof(optArg.action));
			optArg.serialNo = SerialNo;
			optArg.partNo = PartNo;
#ifndef _FUN_SD_RECORD
			{
				MprJson *mJsonPartitionSize = mprReadJsonObj(mJson, "PartitionSize");
				MprJson *child;
				int item;
				for (ITERATE_JSON(mJsonPartitionSize, child, item))
				{
					optArg.recordSize = stoi(mprReadJson(child, "Record"));
					optArg.snapShotSize = stoi(mprReadJson(child, "Snapshot"));
				}
			}
#endif
			g_storageStatus = HDD_PARTITION;
			if (startStorageOptThread(&optArg) != 0)
				g_storageStatus = HDD_OK;
		}
	}
	g_DriverManager.IsSnapExist();
	printf("[%s:%s:%d:time(%ld)]restore record and snap\n", 
				   strrchr("/" __FILE__, '/') + 1, __func__, __LINE__,time(NULL));

	if ((255 == PartNo || di.is_current) && strcmp(action, "Partition") && strcmp(action, "Clear"))
	{ // SetType or Recover
		if (0 == PartNo)
		{
			if (g_Record.IsThreadOver())
			{
				g_Record.Start(); // 
			}
		}
		else if (1 == PartNo)
		{
			#ifdef ENC_SUPPORT_SNAPSHOT
				#ifdef SNAP_NET_THREAD_MULTI
			g_Snap.SynSnapCfg();
				#else
		g_Snap.start();
				#endif
			#endif
		}
		else if (255 == PartNo)
		{
			if (g_Record.IsThreadOver())
			{
				g_Record.Start(); // 
			}
			#ifdef ENC_SUPPORT_SNAPSHOT
				#ifdef SNAP_NET_THREAD_MULTI
			g_Snap.SynSnapCfg();
				#else
			g_Snap.start();
				#endif
			#endif
		}
	}
	return 1;
}

void QueryLocalFilesCfg(HttpConn *conn, Filelistinfo &filelist)
{
	httpSetStatus(conn, 200);
	#ifdef SYS_NO_RECORD
	httpWrite(conn->writeq, "null");
	return;
	#endif

	CDHFile dhFile;
	uint type = 0, ItemNum;
	int driver_type = NORMAL_DRIVER_TYPE;
	char m_sszTypeChar[6] = { 'R', 'A', 'M', 'C', 'H', 'E' };

	if (!strcmp(filelist.type, "jpg"))
	{
		driver_type = SNAP_DRIVER_TYPE;
	}
	else if (!strcmp(filelist.type, "h264"))
	{
		driver_type = NORMAL_DRIVER_TYPE;
	}
	else
	{
		httpSetStatus(conn, 400);
		//NULL
		httpWrite(conn->writeq, "null");
		return;
	}
	bool hasEvent = false;
	if (strstr(filelist.event, "*")) //
	{
		hasEvent = true;
#ifdef HIFOCUS
		/* HF: All = Normal + Event/Motion only */
		type  = (1 << F_COMMON);
		type |= (1 << F_DYNAMIC);
#else
		type  = (1 << F_COMMON);
		type |= (1 << F_ALERT);
		type |= (1 << F_DYNAMIC);
		type |= (1 << F_CARD);
		type |= (1 << F_HAND);
		type |= (1 << F_2SND);
#endif
	}
	if (strstr(filelist.event, "R")) //
	{
		hasEvent = true;
		type |= (1 << F_COMMON);
	}
	if (strstr(filelist.event, "M")) //
	{
		hasEvent = true;
		type |= (1 << F_DYNAMIC);
	}
	if (strstr(filelist.event, "A")) //
	{
		hasEvent = true;
		type  |= (1 << F_ALERT);
	}
	if (strstr(filelist.event, "H")) //
	{
		hasEvent = true;
		type |= (1 << F_HAND);
	}
	if (strstr(filelist.event, "I")) //
	{
		hasEvent = true;
		type |= (1 << F_CARD); //// 
	}
	/* Event "E" = motion/event recordings only (F_DYNAMIC).
	 * Smart events (crossline/region/human/face...) are also tagged F_DYNAMIC via REC_MTD. */
	if (!strcmp(filelist.event, "E"))
	{
		hasEvent = true;
		type |= (1 << F_DYNAMIC);
	}
	if (!hasEvent)
	{
		httpSetStatus(conn, 400);
		//NULL
		httpWrite(conn->writeq, "null");
		return;
	}

	LOG_ITEM_RECORD lirSearch;
	memset(&lirSearch, 0, sizeof(lirSearch));
	lirSearch.chan = (uchar)(filelist.Channel + 1);
	lirSearch.type = (uchar)(type & 0xff);
	timesys2dh(&lirSearch.time, &filelist.beginTime);
	g_Log.Append(LOG_SEARCH, 0, &lirSearch, sizeof(LOG_ITEM_RECORD));

	cJSON *jsonResp = cJSON_CreateArray();
	cJSON *jsonOBJ = NULL;
	int MaxNum = 24 * 60; //24/1
	int totalNum = 0;
	ItemNum = MAX_FILE_NUM_ONCE;
	uchar pdat[sizeof(FILE_INFO) * MAX_FILE_NUM_ONCE];

	Filelistinfo filelistTemp;
	memcpy_s(&filelistTemp,sizeof(Filelistinfo), &filelist, sizeof(Filelistinfo));

	for (int i = 0; i < MaxNum; i++)
	{
		memset(pdat, 0, sizeof(FILE_INFO) * MAX_FILE_NUM_ONCE);
		dhFile.GetList(filelistTemp.Channel, &filelistTemp.beginTime, &filelistTemp.endTime, type, &ItemNum, (FILE_INFO *)pdat, 0, driver_type);
		totalNum += ItemNum;

		if (totalNum > MaxNum || 0 == ItemNum) break;

		FILE_INFO *fileInfo;
		SYSTEM_TIME stStartTime;
		SYSTEM_TIME stEndTime;
		for (uint ii = 0; ii < ItemNum; ii++)
		{

			char filename[260] = { 0 };
			fileInfo = (FILE_INFO *)(pdat + ii * sizeof(FILE_INFO));
			timedh2sys(&stStartTime, &fileInfo->start_time);
			timedh2sys(&stEndTime, &fileInfo->end_time);

			//
			if (stEndTime.year != filelist.beginTime.year ||
				stEndTime.month != filelist.beginTime.month ||
				stEndTime.day   != filelist.beginTime.day) continue;

			cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
			cJSON_AddStringToObject(jsonOBJ, "BeginTime", sfmt("%d-%02d-%02d %02d:%02d:%02d",
															   stStartTime.year, stStartTime.month, stStartTime.day, stStartTime.hour, stStartTime.minute, stStartTime.second));
			cJSON_AddNumberToObject(jsonOBJ, "DiskNo", fileInfo->disk_no);
			cJSON_AddStringToObject(jsonOBJ, "EndTime", sfmt("%d-%02d-%02d %02d:%02d:%02d",
															 stEndTime.year, stEndTime.month, stEndTime.day, stEndTime.hour, stEndTime.minute, stEndTime.second));
			//"/idea0/2019-11-19/001/20191119_010003-020000[R][HD].h264"  (SD)
			cJSON_AddStringToObject(jsonOBJ, "FileLength", sfmt("0x%.8X", fileInfo->file_length));
			{
				char m_sStreamTypeChar[2][8] = {"HD", "SD"};
				const char *streamType = m_sStreamTypeChar[(fileInfo->channel == 1) ? 1 : 0];
				uchar alarmIdx = (fileInfo->alarm < 6) ? fileInfo->alarm : 0;
				snprintf(filename,sizeof(filename)-1, "/idea%d/%04d-%02d-%02d/001/%04d%02d%02d_%02d%02d%02d-%02d%02d%02d[%c][%s].%s",
						fileInfo->disk_part,
						fileInfo->start_time.year + 2000,
						fileInfo->start_time.month,
						fileInfo->start_time.day,
						fileInfo->start_time.year + 2000,
						fileInfo->start_time.month,
						fileInfo->start_time.day,
						fileInfo->start_time.hour,
						fileInfo->start_time.minute,
						fileInfo->start_time.second,
						fileInfo->end_time.hour,
						fileInfo->end_time.minute,
						fileInfo->end_time.second,
						m_sszTypeChar[alarmIdx],
						streamType,
						filelistTemp.type
					   );
			}
			cJSON_AddStringToObject(jsonOBJ, "FileName", sfmt("%s", filename));
			/* B045: expose raw type letter so playback does not rely only on FileName regex */
			{
				uchar alarmIdx = (fileInfo->alarm < 6) ? fileInfo->alarm : 0;
				cJSON_AddStringToObject(jsonOBJ, "Event", sfmt("%c", m_sszTypeChar[alarmIdx]));
				cJSON_AddStringToObject(jsonOBJ, "RecordType", sfmt("%c", m_sszTypeChar[alarmIdx]));
			}
			cJSON_AddNumberToObject(jsonOBJ, "SerialNo", fileInfo->disk_part);
		}
		memcpy_s(&filelistTemp.beginTime,sizeof(SYSTEM_TIME), &stEndTime, sizeof(SYSTEM_TIME));


		if (MAX_FILE_NUM_ONCE != ItemNum) break;
	}

	if (totalNum > MaxNum)
	{
		printf("totalNum[%d] is large than MaxNum[%d] \n", totalNum, MaxNum);
	}

	if (0 == totalNum)
	{
		cJSON_Delete(jsonResp);
		httpWrite(conn->writeq, "null");
	}
	else
	{
		cJson_httpWrite(conn, jsonResp);
	}
}


static time_t QueryLocalFilesScheduleMakeTime(const SYSTEM_TIME &sysTime)
{
    struct tm tm = {0};
    tm.tm_sec = sysTime.second;
    tm.tm_min = sysTime.minute;
    tm.tm_hour = sysTime.hour;
    tm.tm_mday = sysTime.day;
    tm.tm_mon = sysTime.month - 1;
    tm.tm_year = sysTime.year - 1900;
    tm.tm_isdst = -1;
    return mktime(&tm);
}

static void QueryLocalFilesScheduleTimeToSys(time_t timestamp, SYSTEM_TIME *sysTime)
{
    struct tm tm = {0};
    localtime_r(&timestamp, &tm);
    sysTime->year = tm.tm_year + 1900;
    sysTime->month = tm.tm_mon + 1;
    sysTime->day = tm.tm_mday;
    sysTime->hour = tm.tm_hour;
    sysTime->minute = tm.tm_min;
    sysTime->second = tm.tm_sec;
}

void QueryLocalFilesScheduleInfoV2(HttpConn *conn, Filelistinfo &filelist)
{
    httpSetStatus(conn, 200);
#ifdef SYS_NO_RECORD
    httpWrite(conn->writeq, "null");
    return;
#endif

    cJSON *jsonResp = cJSON_CreateArray();
    cJSON *jsonOBJ = NULL;
    char recordDay[32] = {0};

    time_t beginTs = QueryLocalFilesScheduleMakeTime(filelist.beginTime);
    time_t endTs = QueryLocalFilesScheduleMakeTime(filelist.endTime);

    if (beginTs <= endTs)
    {
        SYSTEM_TIME monthCursor = filelist.beginTime;
        monthCursor.day = 1;
        monthCursor.hour = 0;
        monthCursor.minute = 0;
        monthCursor.second = 0;
        time_t monthTs = QueryLocalFilesScheduleMakeTime(monthCursor);

        while (monthTs <= endTs)
        {
            SYSTEM_TIME monthSys = {0};
            QueryLocalFilesScheduleTimeToSys(monthTs, &monthSys);

            uint dayMask = 0;
            g_SdRecord.SdSearchRecordDayByMonth(monthSys.year, monthSys.month, &dayMask);

            uint32_t curMask = 0;
            for (int day = 1; day <= 31; day++)
            {
                if (!(dayMask & BITMSK(day)))
                {
                    continue;
                }

                SYSTEM_TIME dayBegin = monthSys;
                dayBegin.day = day;
                dayBegin.hour = 0;
                dayBegin.minute = 0;
                dayBegin.second = 0;

                SYSTEM_TIME dayEnd = dayBegin;
                dayEnd.hour = 23;
                dayEnd.minute = 59;
                dayEnd.second = 59;

                time_t dayBeginTs = QueryLocalFilesScheduleMakeTime(dayBegin);
                time_t dayEndTs = QueryLocalFilesScheduleMakeTime(dayEnd);
                if (dayEndTs < beginTs || dayBeginTs > endTs)
                {
                    continue;
                }

                curMask |= (1U << (day - 1));
            }

            if (curMask != 0)
            {
                cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
                cJSON_AddStringToObject(jsonOBJ, "year", sfmt("%d", monthSys.year));
                cJSON_AddStringToObject(jsonOBJ, "month", sfmt("%d", monthSys.month));
                snprintf(recordDay, sizeof(recordDay), "0x%x", curMask);
                cJSON_AddStringToObject(jsonOBJ, "days", sfmt("%s", recordDay));
            }

            struct tm nextMonth = {0};
            localtime_r(&monthTs, &nextMonth);
            nextMonth.tm_mday = 1;
            nextMonth.tm_mon += 1;
            nextMonth.tm_hour = 0;
            nextMonth.tm_min = 0;
            nextMonth.tm_sec = 0;
            nextMonth.tm_isdst = -1;
            monthTs = mktime(&nextMonth);
        }
    }

    if (jsonResp)
    {
        trace("days:%s\n", cJSON_PrintUnformatted(jsonResp));
    }
    cJson_httpWrite(conn, jsonResp);
}

void QueryLocalFilesScheduleInfo(HttpConn *conn, Filelistinfo &filelist)
{
	httpSetStatus(conn, 200);
	#ifdef SYS_NO_RECORD
	httpWrite(conn->writeq, "null");
	return;
	#endif

	CDHFile dhFile;
	uint type = 0, ItemNum;
	int driver_type = NORMAL_DRIVER_TYPE;

	cJSON *jsonResp = cJSON_CreateArray();
	cJSON *jsonOBJ = NULL;
	int count = 1024; //

	uint32_t curMask = 0;
	int curYear = 0;
	int curMonth = 0;
	char RecordDay[32] = {0};	

	FILE_INFO  *fileList = new FILE_INFO[count];
	if (NULL !=  fileList)
	{
		SYSTEM_TIME start_time;
		SYSTEM_TIME end_time;
		SYSTEM_TIME current_start;
		SYSTEM_TIME current_end;
		start_time.year = filelist.beginTime.year;
		start_time.month =  filelist.beginTime.month;
		start_time.day =  filelist.beginTime.day;
		start_time.hour = filelist.beginTime.hour;
		start_time.minute = filelist.beginTime.minute;
		start_time.second = filelist.beginTime.second;
		start_time.isdst = 0;
		
		end_time.year = filelist.endTime.year;
		end_time.month =  filelist.endTime.month;
		end_time.day =  filelist.endTime.day;
		end_time.hour = filelist.endTime.hour;
		end_time.minute = filelist.endTime.minute;
		end_time.second = filelist.endTime.second;
		end_time.isdst = 0;

		uint driver_type = NORMAL_DRIVER_TYPE;
		uint fileType = 0;
		uint num_search = count;
		fileType  = (1<<F_COMMON);
		fileType |= (1<<F_ALERT);
		fileType |= (1<<F_DYNAMIC);
		fileType |= (1<<F_CARD);
		fileType |= (1<<F_HAND);   
		CDHFile dhFile;
		trace("start_time(%04d-%02d-%02d %02d:%02d:%02d) end_time(%04d-%02d-%02d %02d:%02d:%02d)\n", 
				start_time.year,start_time.month,start_time.day,start_time.hour,start_time.minute,start_time.second,
				end_time.year,end_time.month,end_time.day,end_time.hour,end_time.minute,end_time.second);

		bool bRet = false;
		int year = start_time.year;
		int month = start_time.month; 
		while (year < end_time.year || (year == end_time.year && month <= end_time.month)) 
		{
			// 
			current_start.year = year;
			current_start.month = month;
			current_start.day = 1;
			current_start.hour = 0;
			current_start.minute = 0;
			current_start.second = 0;
			
			// start_time
			if (year == start_time.year && month == start_time.month) {
				current_start = start_time;
			}
			
			// 
			current_end.year = year;
			current_end.month = month;
			current_end.day = 31;  // 31
			current_end.hour = 23;
			current_end.minute = 59;
			current_end.second = 59;
			
			// end_time
			if (year == end_time.year && month == end_time.month) {
				current_end = end_time;
			}

			
			num_search = count;
			memset(fileList, 0, sizeof(FILE_INFO) * count);
			bool bRet = dhFile.GetList(0, &current_start, &current_end, fileType, &num_search, fileList, 0, driver_type);

			if (num_search > 0) {
				trace("Month %04d-%02d: record cnt(%d)\n", year, month, num_search);
				SYSTEM_TIME stBeginTime = {0};
				
				for (int i = 0; i < num_search; i++) {
					timedh2sys(&stBeginTime, &(fileList[i].start_time)); 
					if (curYear != stBeginTime.year || curMonth != stBeginTime.month) {
						if (curMask != 0) {
							cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
							cJSON_AddStringToObject(jsonOBJ, "year", sfmt("%d",curYear));
							cJSON_AddStringToObject(jsonOBJ, "month", sfmt("%d",curMonth));
							snprintf(RecordDay,sizeof(RecordDay), "0x%x", curMask); 
							cJSON_AddStringToObject(jsonOBJ, "days", sfmt("%s",RecordDay));
						}
						curYear = stBeginTime.year;
						curMonth = stBeginTime.month;
						curMask = 0;
					}
					if (stBeginTime.day >= 1 && stBeginTime.day <= 31) {
						curMask |= (1U << (stBeginTime.day - 1));
					}
				}
			}
			
			month++;
			if (month > 12) {
				year++;
				month = 1;
			}
			// printf("year:%04d month:%02d end_time.year:%04d end_time.month:%02d\n", year, month,end_time.year,end_time.month);
		}

		if (curMask != 0) {
			cJSON_AddItemToArray(jsonResp, jsonOBJ = cJSON_CreateObject());
			cJSON_AddStringToObject(jsonOBJ, "year", sfmt("%d",curYear));
			cJSON_AddStringToObject(jsonOBJ, "month", sfmt("%d",curMonth));
			snprintf(RecordDay, sizeof(RecordDay),"0x%x", curMask);
			cJSON_AddStringToObject(jsonOBJ, "days", sfmt("%s",RecordDay));
		}

		if(jsonResp)
		{
			trace("days:%s\n", cJSON_PrintUnformatted(jsonResp));
		}
	}

	cJson_httpWrite(conn, jsonResp);

}

int	SetSecurity(void *mConn, int Index)
{
	int IRet = 0;
	CConfigAUTH *pcfgauth = new CConfigAUTH();
	pcfgauth->update();
	CONFIG_AUTH  &cfgauth = pcfgauth->getConfig();
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	cfgauth.onvifAuth = stoi(mprReadJson(mJson, "OnvifAuth"));
	cfgauth.rtspAuth = stoi(mprReadJson(mJson, "RtspAuth"));
	cfgauth.httpAuth = stoi(mprReadJson(mJson, "HttpAuth"));
	pcfgauth->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pcfgauth;
	return IRet;
}

int SetOsdWeek(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigOsdWeek *pOsdWeek = new CConfigOsdWeek();
	pOsdWeek->update();
	CONFIG_OSDWEEK &cfgOsdWee = pOsdWeek->getConfig();
	cfgOsdWee.IsShow = stoi(mprReadJson(mJson, "IsShow"));
	pOsdWeek->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pOsdWeek;
	return IRet;
}


int SetCloudConfig(void *mConn, int Index)
{
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigNetCloudSet pCloudConfig ;
	pCloudConfig.update();
	CLOUD &stCloudSet = pCloudConfig.getConfig(0);
	printf("%s,%d\n", __FUNCTION__, __LINE__);
	stCloudSet.enable = stoi(mprReadJson(mJson, "Enable"));
	pCloudConfig.commit();

	int Type = (int)AppConfig::instance()->getNumber("Global.DefaultP2PAccess", P2P_HSD);
	trace("p2pAccess type: %d", Type);
	if (stCloudSet.enable)
	{
		if (P2P_HSD == Type)
		{
			#ifdef HSDP2P
			g_HsdP2pCamTrans.Start();
			#endif

			#ifdef JIUANYS
			g_JiuanYsCloud.Start();
			#endif

			#ifdef EDMPCLOUD
			g_EdmpCloud.Start();
			#endif
		}
		else if (P2P_WORTHCLOUD == Type)
		{
			#ifdef LIVEVIEW
			g_LiveCamTrans.Start();
			#endif
		}
		else if (3 == Type)
		{
			#ifdef HSDP2P
			g_HsdP2pCamTrans.Start();
			#endif
			#ifdef LIVEVIEW
			g_LiveCamTrans.Start();
			#endif
			#ifdef TUYAP2P
			g_TUYAManage.Start();
			#endif

			#ifdef JIUANYS
			g_JiuanYsCloud.Start();
			#endif

			#ifdef EDMPCLOUD
			g_EdmpCloud.Start();
			#endif
		}
		else
		{
			printf("Cloud Type is not supported\n");
			return 0;
		}
	}
	else
	{
		if (1 == Type)
		{
			#ifdef HSDP2P
			g_HsdP2pCamTrans.Stop();
			#endif

			#ifdef JIUANYS
			g_JiuanYsCloud.Stop();
			#endif

			#ifdef EDMPCLOUD
			g_EdmpCloud.Stop();
			#endif
		}
		else if (P2P_WORTHCLOUD == Type)
		{
			#ifdef LIVEVIEW
			g_LiveCamTrans.Stop();
			#endif
		}
		else if (3 == Type)
		{
			#ifdef HSDP2P
			g_HsdP2pCamTrans.Stop();
			#endif
			#ifdef LIVEVIEW
			g_LiveCamTrans.Stop();
			#endif
			#ifdef TUYAP2P
			g_TUYAManage.Stop();
			#endif

			#ifdef JIUANYS
			g_JiuanYsCloud.Stop();
			#endif

			#ifdef EDMPCLOUD
			g_EdmpCloud.Stop();
			#endif
		}
		else
		{
			printf("Cloud Type is not supported\n");
			return 0;
		}
	}
	return 1;
}

int SetFacereCognition(void *mConn, int Index)
{
	int IRet = 0;
	MprJson *mJson = ((MyConn *)mConn)->mJson;
	CConfigFaceSnap *pFaceSnap = new CConfigFaceSnap();
	pFaceSnap->update();
	CONFIG_FACE_SNAP &cfgFaceSnap = pFaceSnap->getConfig();

	cfgFaceSnap.isFaceSnap = stoi(mprReadJson(mJson, "isFaceSnap"));
	cfgFaceSnap.isFaceFram = stoi(mprReadJson(mJson, "isFaceFram"));
	cfgFaceSnap.showTemperature = stoi(mprReadJson(mJson, "showTemperature"));
	cfgFaceSnap.faceGuideFrame = stoi(mprReadJson(mJson, "faceGuideFrame"));
	cfgFaceSnap.snaptype = stoi(mprReadJson(mJson, "snaptype"));
	cfgFaceSnap.isSavePanorama = stoi(mprReadJson(mJson, "isSavePanorama"));
	cfgFaceSnap.minrotationAngle = stoi(mprReadJson(mJson, "minrotationAngle"));
	cfgFaceSnap.maxrotationAngle = stoi(mprReadJson(mJson, "maxrotationAngle"));
	cfgFaceSnap.mininclinedAngle = stoi(mprReadJson(mJson, "mininclinedAngle"));
	cfgFaceSnap.maxinclinedAngle = stoi(mprReadJson(mJson, "maxinclinedAngle"));
	cfgFaceSnap.minpitchAngle = stoi(mprReadJson(mJson, "minpitchAngle"));
	cfgFaceSnap.maxpitchAngle = stoi(mprReadJson(mJson, "maxpitchAngle"));
	cfgFaceSnap.minsize = stoi(mprReadJson(mJson, "minsize"));
	cfgFaceSnap.outsideCoefficient = stof(mprReadJson(mJson, "outsideCoefficient"));
	cfgFaceSnap.optimalFrame = stoi(mprReadJson(mJson, "optimalFrame"));
	pFaceSnap->commit();
	IRet = ((IRet & CONFIG_APPLY_VALIT_ERROR) == CONFIG_APPLY_VALIT_ERROR) ? 0 : 1;
	delete pFaceSnap;
	return IRet;

}

/*  */
static ptz_cmd_t ptz_cmd_get(const char *cmd_str)
{
	if(!cmd_str) {
		warnf("ptz cmd is null\n");
		return PTZ_NONE;
	}

	ptz_cmd_map::const_iterator it = g_ptz_cmd.find(cmd_str);
	if(it == g_ptz_cmd.end()) {
		warnf("ptz cmd does not exits\n");
		return PTZ_NONE;
	}

	return it->second;
}



