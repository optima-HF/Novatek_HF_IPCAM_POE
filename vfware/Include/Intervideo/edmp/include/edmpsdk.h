#ifndef __EDMPSDK_H__
#define __EDMPSDK_H__

#ifdef __cplusplus
extern "C"
{
#endif

#define EDMP_API

#include "edmpsdk_struct.h"

    /**
     * @brief Get SDK version
     *
     * @return EDMP_API const*
     */
    EDMP_API const char *EDMPSDKGetVersion(void);

    /**
     * @brief SDK Initialisation
     *
     */
    EDMP_API int EDMPSDKInit(struct EDMPSDKDeviceInfo *device, const char *encSn, const char *chipId, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, void *ctx);

    /**
     * @brief SDK Initialisation
     *
     */
    EDMP_API int EDMPSDKInit_V2(struct EDMPSDKDeviceInfo *device, const char *encSn, const char *chipId, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, char *ca, int caLen, char *cert_svr, int cert_port, void *ctx);
    EDMP_API int EDMPSDKInit_V3(struct EDMPSDKDeviceInfo *device, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, char *ca, int caLen, char *cert_svr, int cert_port, void *ctx);
    EDMP_API int EDMPSDKInit_V4(struct EDMPSDKDeviceInfo *device, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, char *ca, int caLen, char *cert_svr, int cert_port, char *apiDomainPrefix, char *apiDomainSuffix, void *ctx);

    /**
     * @brief SDK Initialisation of wakeup
     */
    EDMP_API int EDMPSDKWakeupInit(struct EDMPSDKDeviceInfo *device, const char *encSn, const char *chipId, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, char *ca, int caLen, char *cert_svr, int cert_port, void *ctx);
    EDMP_API int EDMPSDKWakeupInit_V2(struct EDMPSDKDeviceInfo *device, struct EDMPSDKCallback *callback, struct EDMPSDKLogInfo *logInfo, struct EDMPSDKNgwInfo *ngw, char *ca, int caLen, char *cert_svr, int cert_port, void *ctx);
    /**
     * @brief Deinitialise the SDK
     *
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKDeinit(void);

    /**
     * @brief Setting the log output level
     *
     * @param logLevel See EDMP_LOG_LEVEL_ macro definition for details
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKSetLogLevel(int logLevel);

    /**
     * @brief Initialise property publish
     *
     * @return
     */
    EDMP_API void *EDMPSDKPublishInit(void);

    /**
     * @brief Add properties to be pushed
     *
     */
    EDMP_API int EDMPSDKPropertyAdd(const void *publishHandle, const unsigned int key, const char *keyName, const EDMPSDKDataType_en valueType, const void *value, const int valueSize);

    /**
     * @brief Publishing Properties
     *
     * @param publishHandle
     * @return
     */
    EDMP_API int EDMPSDKPublish(const void *publishHandle);

    /**
     * @brief Destroy property publish handles
     *
     * @param publishHandle
     * @return EDMP_API
     */
    EDMP_API void EDMPSDKPublishDeinit(void *publishHandle);

    /**
     * @brief Device reset
     *
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKReset();

    /**
     * @brief timer reset
     *
     * @return EDMP_API
     */
    EDMP_API void EDMPSDKResetTimers();

    /**
     * @brief Initiate distribution network bonding
     *
     * @param bindMode
     * @param mac
     * @return EDMP_API
     */
    EDMP_API bool EDMPSDKBindStart(const int bindMode, const char *mac);

    /**
     * @brief End of distribution network bonding
     *
     * @return EDMP_API
     */
    EDMP_API bool EDMPSDKBindStop();

    /**
     * @brief Alarm started.
     *
     * @param params
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKAlarmStart(EDMPSDKAlarmStartParams_st *params) __attribute__((deprecated("Please use EDMPSDK AlarmStartV2 or EDMPSDK AlarmStartV3 instead.")));
    EDMP_API int EDMPSDKAlarmStartV2(EDMPSDKAlarmStartV2Params_st *params);
    /**
     * @brief Alarm started.
     *
     * @param params
     * @param oss if the oss is not zero, then activate cloud storage recording.
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKAlarmStartV3(EDMPSDKAlarmStartV2Params_st *params, int oss);

    EDMP_API int EDMPSDKAlarmStartV4(EDMPSDKAlarmStartV3Params_st *params, int oss);

    /**
     * @brief Custom Alarm push
     *
     * @param params
     * @param tokenUrl Token server address for pushing alarm images
     * @param pushUrl Address for pushing alert messages
     * @param oss if the oss is not zero, then activate cloud storage recording.
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKCustomAlarmPush(EDMPSDKAlarmStartV2Params_st *params, const char *tokenUrl, const char *pushUrl, int oss);

    /**
     * @brief Alarm stop
     *
     * @param alarmType
     * @param msgType give priority to use if valid

     * @return EDMP_API
     */
    EDMP_API int EDMPSDKAlarmStop(const EDMPSDKAlarmType_en alarmType, char *msgType, int channel, EDMPSDKStreamType_en streamType);

    /**
     * @brief Check and update
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKOTACheck();

    /**
     * @brief 
     * 
     * @param fwType 
     * @param isAuto 
     * @param isSilence 
     * @return  
     */
    EDMP_API int EDMPSDKOTACheckV2(int fwType, bool isAuto, bool isSilence);

    /**
     * @brief Input QR code data
     *
     * @param data
     * @param dataSize
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKInputQrCode(char *data, int dataSize);

    /**
     * @brief Trigger attribute reporting
     *
     * @return
     */
    EDMP_API int EDMPSDKPropertyReport(void);

    /**
     * @brief Start the streaming protocols supported by the SDK
     *
     * @param protocol
     * @param ssl
     * @return EDMP_API
     */
    EDMP_API int EDMPSDKStartStreamProtocol(int protocol, int ssl);

    /**
     * @brief Stops the streaming protocol initiated by the SDK
     *
     * @param protocol
     * @return EDMP_API
     */
    EDMP_API void EDMPSDKStopStreamProtocol(int protocol);

    /**
     * @brief Gets the address of the specified stream protocol, only one can be specified.
     *
     * @param protocol
     * @param effective_time
     * @param channel
     * @param streamType
     * @param url
     * @param urlSize
     * @return
     */
    EDMP_API int EDMPSDKGetProtocolLiveAddress(int protocol, unsigned int effective_time, int channel, EDMPSDKStreamType_en streamType, char *url, int urlSize);

    /**
     * @brief Gets the playback address of the specified stream protocol, only one can be specified.
     *
     * @param protocol
     * @param effective_time
     * @param channel
     * @param startTime
     * @param endTime
     * @param url
     * @param urlSize
     * @return
     */

    EDMP_API int EDMPSDKGetProtocolReplayAddress(int protocol, unsigned int effective_time, int channel, unsigned int startTime, unsigned int endTime, char *url, int urlSize);

    /**
     * @brief Initialise the Onvif service, note that it must be initialised after the network is working.
     *
     * @return
     */
    EDMP_API int EDMPSDKOnvifInit();

    /**
     * @brief Counter-initialising the Onvif service
     *
     * @return EDMP_API
     */
    EDMP_API void EDMPSDKOnvifDeinit();

    /**
     * @brief set privacy mode, if device support, this API must be use,if no maybe get wrong result
     * param privacyMode 0 close 1 open
     * @return KP2P_API
     */

    EDMP_API void EDMPSDKPricavyModeSet(int privacyMode);
    EDMP_API void EDMPSDKPricavyModeSetV2(int channel, int privacyMode);
    /**
     * @brief get bluetooth broadcast name to client found it
     * param deviceId device id
     * param broadcastName save broadcast name buffer
     * param broadcastNameSize  broadcastName size

     * @return KP2P_API
     */

    EDMP_API int EDMPSDKBluetoothBroadcastNameGet(char *deviceId, char *broadcastName, int broadcastNameSize);

    /**
     * @brief parse recv frome bluetooth data
     * param bluetoothData bluetooth package data
     * param bluetoothDataSize bluetooth package data size
     * NOTE : bluetoothData The Bluetooth broadcast protocol header must be removed,
     * just only need 0x07(A complete list of 128 bit service classes uuid) data
     * eg:bluetoothData=03094a41020a01110703b1763d41303d7326303d6cc90b0109
     * after deleting the bluetooth broadcast protocol header, 128 bit service classes uuid is bluetoothData=0703b1763d41303d7326303d6cc90b0109
     * @return KP2P_API
     */

    EDMP_API int EDMPSDKBluetoothDataParse(char *bluetoothData, int bluetoothDataSize);

    /**
     * @brief upload softprobe
     * @param params refer to struct
     * @param chn channel ,begin from 0
     * @return 0 success other failed
     */
    EDMP_API int EDMPSDKSoftprobeUpload(EDMPSDKSoftprobeUpload_t *params, int chn);

    EDMP_API int EDMPSDKSoftprobeUploadV2(EDMPSDKSoftprobeUpload_t *params, int chn);

    /**
     * @brief upload log
     * @param log log content
     * @param len log content length
     * @return 0 success other failed
     */
    EDMP_API int EDMPSDKRealTimeLogUpload(const char *log, int len);
    /**
     * @brief send oob frame
     * param oobData oob frame data
     * param oobDataLen oob frame data len
     * param chn  channel

     * @return EDMP_API 0 success other failed
     */

    int DMPSDKOOBSend(void *oobData, int oobDataLen, int chn);

    /**
     * @brief set turn server address
     * @param server
     * @param sid
     * @param cert
     */
    EDMP_API int EDMPSDKSetTurnAddress(const EDMPSDKServerAddress_st *server, const unsigned int sid);

    /**
     * @brief set mqtt server address
     * @param server
     * @param ngw
     * @param cert
     */
    EDMP_API int EDMPSDKSetMQTTAddress(const EDMPSDKServerAddress_st *server);
    EDMP_API int EDMPSDKResetMQTTAddress(const EDMPSDKServerAddress_st *server);

    /**
     * @brief set api server address and push server address
     * @param apiServer
     * @param pushServer
     * @param cert
     */
    EDMP_API int EDMPSDKSetApiAddress(const EDMPSDKServerAddress_st *apiServer, const EDMPSDKServerAddress_st *pushServer);
    EDMP_API int EDMPSDKResetApiAddress(const EDMPSDKServerAddress_st *apiServer, const EDMPSDKServerAddress_st *pushServer);

    /**
     * @brief get cert from server
     * @param endpoint the endpoint address of server
     * @param cert the buffer to save cert
     * @param certLen the length of cert buffer
     * @return > 0, the length of cert; < 0, error code
     * NOTE: the cert buffer must be large enough to save the cert,
     */
    EDMP_API int EDMPSDKGetCert(const char *endpoint, char *cert, int certLen);

    /**
     * @brief Suspend the MQTT client. Once suspended, the client will disconnect when idle and will not reconnect.
     * 
     * @return None
     */
    EDMP_API void EDMPSDKMQTTSuspend();
    /**
     * @brief Restore the MQTT client. If it was previously suspended, it will reconnect to the MQTT server. If it was not suspended, this interface will not perform any action.
     * 
     * @return None
     */
    EDMP_API void EDMPSDKMQTTResume();

    /**
     * @brief set the buffer size.This interface must be called before initialization.
     *
     * @param size The buffer size must be greater than the maximum frame size.
     * @return EDMP_API
     */
    EDMP_API void EDMPSDKSetBufferSize(unsigned int size);

    /**
     * @brief Obtain the subdevice authorization code
     * 
     * @param [in] subId Subdevice Unique Identifier
     * @param [in] subVendor Sub-device manufacturers
     * @param [in] subModel Sub-device Model
     * @param [out] subKey Platform-assigned device ID,Caller allocates memory
     * @param [out] subPid Platform-assigned product ID,Caller allocates memory
     * @param [out] subSecret Platform-assigned device Secret,Caller allocates memory
     * @return Returns 0 on success, otherwise returns an error. 
     */
    EDMP_API int EDMPSDKGetSubAuthCode(const char *subId, const char *subVendor, const char *subModel, char *subKey, int subKeyLen, char *subPid, int subPidLen, char *subSecret, int subSecretLen);

    /**
     * @brief Add Sub-Device, The parameter is obtained through the EDMPSDKGetSubAuthCode interface.
     * or directly from the child device
     * @param channel
     * @param subKey 
     * @param subPid 
     * @param subSecret 
     * @param subName
     * @param subNameLen
     * @param isDmpDevice
     * @return Returns 0 on success, otherwise returns an error.  
     */
    EDMP_API int EDMPSDKAddSubDevice(const int channel, const char *subId, const char *subPid, const char *subSecret, const char *subName , const int subNameLen, const int isDmpDevice);

    /**
     * @brief Delete Subdevice
     * 
     * @param subKey 
     * @param isDmpDevice
     * @return Returns 0 on success, otherwise returns an error.   
     */
    EDMP_API int EDMPSDKDelSubDevice(const char *subId, const int isDmpDevice);

    /**
     * @brief Sub-device OTA Inspection
     * Note: During OTA updates for child devices, regardless of whether the SDK downloads the firmware, the device must independently call EDMPSDKPushSubOTAProgress to report OTA progress.
     * @param subInfo Basic Parameters of Sub-Devices
     * @param subVersion Subdevice Firmware Version
     * @param subVersionNo Subdevice Firmware Version Number
     * @param otaType Three types: if App-triggered then 0, if Device-triggered then 1, otherwise Silent upgrade
     * @param fwType Firmware Type, Not Yet Enabled
     * @return Returns 0 on success, otherwise returns an error.    
     */
    EDMP_API int EDMPSDKCheckSubOTA(struct EDMPSDKSubDeviceInfo *subInfo, const char *subVersion, const char *subVersionNo, const int otaType, const int fwType);

    /**
     * @brief Upload Sub-Device OTA Progress
     * 
     * @param subInfo Basic Parameters of Sub-Devices
     * @param subVersion Subdevice Firmware Version.If the update is complete, the new version must be reported.
     * @param subVersionNo Subdevice Firmware Version Number.If the update is complete, the new version number must be reported.
     * @param fwType Firmware Type, Not Yet Enabled
     * @param otaStatus Current Status
     * @param otaProgress Upgrade Progress, 0-100
     * @param errorCode Custom error code, set to 0 when no error occurs
     * @param errorMsg Custom Error Messages
     * @return Returns 0 on success, otherwise returns an error. 
     */
    EDMP_API int EDMPSDKPushSubOTAProgress(struct EDMPSDKSubDeviceInfo *subInfo, const char *subVersion, const char *subVersionNo, const int fwType, const DMPSDK_OTA_STATUS_en otaStatus, const int otaProgress, const int errorCode, const char *errorMsg);

    /**
     * @brief Subdevice reports a single attribute
     * 
     * @param subInfo Basic Parameters of Sub-Devices
     * @param subPmId Object Model ID
     * @param subPmName Object Model Name
     * @param value attribute value
     * @param valueType Value data type
     * @param valueSize Value Data Length
     * @return Returns 0 on success, otherwise returns an error.  
     */
    EDMP_API int EDMPSDKPublishSubSingleProperty(struct EDMPSDKSubDeviceInfo *subInfo, const unsigned int pmId, const char *pmName, const char *value, const EDMPSDKDataType_en valueType, const int valueSize);

    /**
     * @brief Initialize batch reporting handle for attributes
     * 
     * @param topic Specify a topic; may be NULL. If not specified, the default topic is used.
     * @param subInfo Basic Parameters of Sub-Devices
     * @return Returns a valid handle on success; returns NULL on failure. 
     */
    EDMP_API void* EDMPSDKPublishSubInit(const char *topic, struct EDMPSDKSubDeviceInfo *subInfo);

    /**
     * @brief Add the attributes to be reported
     * 
     * @param handle Return value of EDMPSDKPublishSubInit
     * @param pmId Object Model ID
     * @param pmName Object Model Name
     * @param value Attribute value
     * @param valudType Value data type
     * @param valueSize Value data length
     * @return Returns 0 on success, otherwise returns an error.   
     */
    EDMP_API int EDMPSDKPublishSubAddProperty(const void *handle, const unsigned int pmId, const char *pmName, const char *value, const EDMPSDKDataType_en valueType, const int valueSize);

    /**
     * @brief Report added attributes
     * 
     * @param handle Return value of EDMPSDKPublishSubInit
     * @return Returns 0 on success, otherwise returns an error.    
     */
    EDMP_API int EDMPSDKPublishSubPush(const void *handle);

    /**
     * @brief Release batch reporting handles
     * 
     * @param handle Return value of EDMPSDKPublishSubInit
     * @return None 
     */
    EDMP_API void EDMPSDKPublishSubDeinit(const void *handle);

    /**
     * @brief Retrieve the list of child devices; data is returned via a callback function OnSubDeviceList.
     * 
     * @return Returns 0 on success, otherwise returns an error.     
     */
    EDMP_API int EDMPSDKGetSubDevices();

    /**
     * @brief Retrieve the list of local users
     * 
     * @param userType User Type;1: Administrator;2: Regular User;3: Periodic Temporary User;4: One-Time Temporary User;5: Local Dynamic Key;N: Other Extensible;
     * @return EDMP_API 
     */
    EDMP_API int EDMPSDKGetLocalUser(int userType);

    /**
     * @brief Obtain a dynamic key
     * 
     * @param dynamicKey The dynamic key returned after a successful call is 64 bytes in length. The device should allocate sufficient memory for this key.
     * @param userNo Returned User ID. Memory allocated by the device
     * @return Returns 0 on success, otherwise indicates failure.
     */
    EDMP_API int EDMPSDKGetDynamicKey(char *dynamicKey, int dynamicKeyLen, char *userNo, int userNoKeyLen);

    /**
     * @brief Add a local user to the device
     * 
     * @param userType User Type;1: Administrator;2: Regular User;3: Periodic Temporary User;4: One-Time Temporary User;5: Local Dynamic Key;N: Other Extensible;
     * @param userNo User ID
     * @param userName User Name
     * @param effectiveStartTime Validity Start Time; Unit: Second-level timestamp
     * @param effectiveEndTime Expiration Date; Unit: Second-level timestamp
     * @param ext Extended fields; JSON string format
     * @return Returns 0 on success, otherwise fails. 
     */
    EDMP_API int EDMPSDKAddLocalUser(const int userType, const char *userNo, const char *userName, const unsigned int effectiveStartTime, const unsigned int effectiveEndTime, const char *ext);

    /**
     * @brief Delete local users on the device
     * 
     * @param userNo 
     * @return Returns 0 on success, otherwise fails.  
     */
    EDMP_API int EDMPSDKDelLocalUser(const char *userNo);

    /**
     * @brief Clear all local users from the device
     * 
     * @return Returns 0 on success, otherwise fails.   
     */
    EDMP_API int EDMPSDKCleanLocalUser();

    /**
     * @brief Report child device status
     * 
     * @param subInfo Basic Parameters of Sub-Devices
     * @param status child device status. 1: Online; 2: Offline; 3: Sleep
     * @return None 
     */
    EDMP_API void EDMPSDKPushSubDeviceStatus(struct EDMPSDKSubDeviceInfo *subInfo, int status);

        /**
     * @brief Return OSS already upload record duration.
     *
     * @param chn channel.
     * @return >= 0, the length of record duration(ms); < 0, no start oss record.
     */
    EDMP_API int64_t EDMPSDKOssUploadDuration(int chn);

    /**
     * @brief Enable or disable log uploads
     * 
     * @param enable 0 indicates off, non-zero indicates on.
     * @return None 
     */
    EDMP_API void EDMPSDKLogUploadEnable(int enable);

	EDMP_API void EDMPSDKDisableP2P();

#ifdef __cplusplus
}
#endif

#endif
