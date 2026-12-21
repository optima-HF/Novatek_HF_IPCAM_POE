/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: PahoMQTTClient.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAHO_MQTT_CLIENT_H__
#define __PAHO_MQTT_CLIENT_H__

#include "MQTTClient.h"
#include "MultiTask/Thread.h"

using namespace std;

#ifdef MQTT_CLIENT

typedef int (*pMessageArrivedCB)(void *context, char *topicName, int topicLen, MQTTClient_message *message);
typedef void (*pConnlostCB)(void *context, char *cause);


typedef struct
{
  char host[128];
  //int port;
  char name[32];
  char password[32];
  char subTopic[128]; //
  char clientID[32];
  pMessageArrivedCB msgcb;
  pConnlostCB lostcb;
  int qos;
  int keepalive;
}StPahoMqttConfig;

class PahoMqttClient:public CThread
{
public:	
	PahoMqttClient();

	bool Start(StPahoMqttConfig &stPahoMqttConfig);
	bool Stop();	

    void setConnectConfig(StPahoMqttConfig &stPahoMqttConfig);
    bool publishMessage(char *topic, string data, int len);
    bool getStatus();
    void setRunFlag(bool enable);
    void setConnectServerAgian();
    int getRcValue();
	
private:
    static void connlost(void *context, char *cause);
    bool subscribeTopic();
    bool unsubscribeTopic();

	void ThreadProc();

private:
    StPahoMqttConfig m_config;

    MQTTClient m_client;

    bool m_status;
    int connectRcValue;
};

#endif //MQTT_CLIENT

#endif
