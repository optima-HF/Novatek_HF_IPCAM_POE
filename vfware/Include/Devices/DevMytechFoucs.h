/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DevMytechFoucs.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __DEV_MTTECH_FOUCS_H__
#define __DEV_MTTECH_FOUCS_H__

#include "MultiTask/Thread.h"
#include "Main.h"
#include "System/Object.h"
#include "System/Packet.h"
#include <vector>
#include <cstdint>
#include <string>

// ID
enum DeviceID {
    DEVICE_IPC = 0x79,
    DEVICE_AF = 0x78,
    DEVICE_PTZ = 0x77,
    DEVICE_POWER = 0x76
};

// 
enum ReadWriteCmd {
    CMD_READ = 0x78,  // 
    CMD_WRITE = 0x79  // 
};

// 
enum DataType {
    TYPE_PELCO_D = 0x18,  // PELCO-D
    TYPE_AF_DATA = 0x19,  // AF
    TYPE_ZOOM_READ = 0x40, // ZOOM
    TYPE_ZOOM_WRITE = 0x41 // ZOOM
};

// 
enum ModuleID {
    MODULE_SYSTEM = 0x00,
    MODULE_FOCUS = 0x01,
    MODULE_EZOOM = 0x02,
    MODULE_UPGRADE = 0x04,
    MODULE_LIGHT = 0x05,
    MODULE_AE = 0x06
};

// 
enum FocusMode {
    FOCUS_MANUAL = 0x00,
    FOCUS_AFTER_ZOOM = 0x01,
    FOCUS_AFTER_ZOOM_PTZ = 0x02,
    FOCUS_FULL_AUTO = 0x03
};

// 
enum DayNightMode {
    DAYNIGHT_AUTO = 0x00,
    DAYNIGHT_NIGHT = 0x01,
    DAYNIGHT_DAY = 0x02,
    DAYNIGHT_EXTERNAL = 0x03
};

// 
struct ResponseResult {
    bool success;
    std::string message;
    std::vector<uint8_t> data;
    
    ResponseResult() : success(false) {}
    ResponseResult(bool s, const std::string& msg, const std::vector<uint8_t>& d = {})
        : success(s), message(msg), data(d) {}
};

// 
struct VersionInfo {
    std::string version;
    std::string deviceType;
    
    VersionInfo() {}
    VersionInfo(const std::string& ver, const std::string& type)
        : version(ver), deviceType(type) {}
};

// AF
typedef struct {
	// AFFV2 - High BandPass filter
    unsigned char high_freq_low;        //byte1AF
    unsigned char high_freq_high;       //byte2AF
    // AFFV1 - Low BandPass filter 
    unsigned char low_freq_low;         //byte3AF
    unsigned char low_freq_high;        //byte4AF
    unsigned char agc_data;             //byte5: AGC 
    unsigned char image_color;          //byte6: 
    unsigned char high_light_cnt;       //byte7: 
} mytechAFData;

class DevMytechFoucs : public CThread {
public:
	PATTERN_SINGLETON_DECLARE(DevMytechFoucs);
    DevMytechFoucs();
    ~DevMytechFoucs();

	bool Start(void);
	bool Stop(bool bWaited = false);
	
private:
	// 
    bool openSerial(const std::string& device, int baudrate = 115200);
    void closeSerial();
    bool isConnected() const;
    
    // 
    void setResponseTimeout(int timeout_ms) { response_timeout_ms_ = timeout_ms; }

    // AFZOOM
    std::vector<uint8_t> buildV1Packet(uint8_t rw_cmd, uint8_t data_type, 

                                          const std::vector<uint8_t>& data = {});    
    // 
    bool sendV1Packet(uint8_t rw_cmd, uint8_t data_type, const std::vector<uint8_t>& data = {});

	// 
    ResponseResult sendV1PacketWithResponse(uint8_t rw_cmd, uint8_t data_type,
                                               const std::vector<uint8_t>& data = {},
                                               int expected_data_length = 0);
	// V2
    std::vector<uint8_t> buildV2Packet(uint8_t sender, uint8_t receiver, 
                                      uint16_t subcmd, const std::vector<uint8_t>& data = {});
	// V2
    bool sendV2Packet(uint8_t sender, uint8_t receiver, 
                     uint16_t subcmd, const std::vector<uint8_t>& data = {});
    
    // V2
    ResponseResult sendV2PacketWithResponse(uint8_t sender, uint8_t receiver,
                                           uint16_t subcmd, const std::vector<uint8_t>& data = {},
                                           int expected_data_length = 0);
    
    // 
    VersionInfo queryVersion(uint8_t target);
    bool rebootDevice(uint8_t target);
    bool selfTest(uint8_t target);
    bool factoryReset(uint8_t target);
    bool queryPTZStatus(uint8_t target);
    
    // 
    bool setFocusMode(uint8_t focusMode);
    bool queryFocusMode();
    bool triggerAutoFocus();
    bool queryAutoFocusStatus();
    bool setObjectDistance(uint16_t distance); // 
    
    // 
    bool queryDZoomStatus();
    bool controlEZoom(int direction); // +1: , -1: , 0: 
    bool setEZoomPosition(uint8_t position);
    bool queryEZoomPosition();
    
    // 
    bool queryDayNightMode();
    bool setDayNightMode(uint8_t mode);// 
    bool queryDayNightStatus();
    bool queryLightSensor();
    bool setLightSensitivity(uint8_t sensitivity);
    bool setLightBrightness(uint8_t group, uint8_t brightness);// 
    
    // PELCO-D
    std::vector<uint8_t> buildPelcoDPacket(uint8_t address, uint8_t cmd1, 
                                          uint8_t cmd2, uint8_t data1 = 0, uint8_t data2 = 0);
    bool sendPelcoDCommand(uint8_t data_type, uint8_t address, uint8_t cmd1, uint8_t cmd2, 
                          uint8_t data1 = 0, uint8_t data2 = 0);
public:    
    // 
    bool motorStop();
	bool motorSetDirection(unsigned int ptzcmd,unsigned int speed);
    
    // 
    bool motorSetZoom(int stat);
    
    // 
    bool motorSetFocus(int stat);
    
    // 
    bool motorSetAperture(int stat);
    
    // 
    bool motorSetPreset(uint8_t preset);
    bool motorClearPreset(uint8_t preset);
    bool motorGotoPreset(uint8_t preset);
private:    
    // 
    bool motorSetAuxiliary(uint8_t auxNum, bool on);

	// AF
	bool sendAFData(const std::vector<uint8_t>& data);

	// zoom
	bool sendZoomReadCommand(const std::vector<uint8_t>& data);
	bool sendZoomWriteCommand(const std::vector<uint8_t>& data);

private:
	void ThreadProc();
    uint8_t calculateChecksum(const std::vector<uint8_t>& data);
    bool sendData(const std::vector<uint8_t>& data);
    std::vector<uint8_t> receiveData(size_t expected_length, int timeout_ms = 1000);
    
    // 
    ResponseResult parseV2Response(const std::vector<uint8_t>& packet, uint16_t expected_subcmd);
    ResponseResult parseV1Response(const std::vector<uint8_t>& packet, uint8_t expected_data_type);
    // 
    VersionInfo parseVersionResponse(const std::vector<uint8_t>& data);
    // 
    bool validateV2Packet(const std::vector<uint8_t>& packet);
    bool validateV1Packet(const std::vector<uint8_t>& packet);

protected:
	volatile VD_BOOL	m_bLoop;
	volatile VD_BOOL	m_bWaitThreadExit;

private:
	int serial_fd_;
	bool connected_;
	int response_timeout_ms_;
	
	enum {
		WEB_PTZ_STOP = 0,
		WEB_PTZ_RIGHT = 1,
		WEB_PTZ_LEFT = 2,
		WEB_PTZ_UP = 3,
		WEB_PTZ_DOWN = 4,
		WEB_PTZ_UP_LEFT = 5,
		WEB_PTZ_DOWN_LEFT = 6,
		WEB_PTZ_UP_RIGHT = 7,
		WEB_PTZ_DOWN_RIGHT = 8,
	};
	enum {
		PTZ_STOP = 0,
		PTZ_UP = 0x08,
		PTZ_DOWN = 0x10,
		PTZ_LEFT = 0x04,
		PTZ_RIGHT = 0x02,
		PTZ_UP_LEFT = 0x0C,
		PTZ_DOWN_LEFT = 0x14,
		PTZ_UP_RIGHT = 0x0A,
		PTZ_DOWN_RIGHT = 0X12
	};
    // 
    static const std::vector<uint8_t> PROTOCOL_HEADER;
};

#define g_DevMytechFoucs (*DevMytechFoucs::instance())

#endif

