/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtspHttp.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __RTSP_HTTP_H__
#define __RTSP_HTTP_H__
/*
* Copyright (c) 2009, visiondigi
* All rights reserved.
*
* DH_HTTP.h
* 
* vd_httpvd_http rtsp
*
* 1.0
* zdx
* 20091223
*
*/

#include "httpxml/http/VD_HTTP.h"


/////////////////////////////////////////////////////////////
class RtspHTTPCommon : public CommonLib::HTTPCommon
{

    public:
    
    RtspHTTPCommon(CommonLib::MSG_TYPE enType);

    virtual ~RtspHTTPCommon(void);

    int maxForwards;
    std::string contact;

    StrList viaList;
    std::string from;
    std::string to;

    std::string cseq;
    std::string callID;
    std::string date;
    std::string xClientAddress;
    std::string xTransactionID;
    std::string setCookie;
    std::string server;
    std::string cookie;
    std::string acceptEncoding;
    std::string acceptLanguage;
    std::string allow;
    int bandwidth;
    int blockSize;
    std::string scale;
    std::string speed;
    std::string conference;
    std::string connection;
    std::string contentBase;
    std::string contentEncoding;
    std::string contentLanguage;
    std::string range;
    std::string rtpInfo;
    std::string session;
    std::string timestamp;
    std::string transport;
    std::string wwwAuthenticate;
    std::string strauthor;
    std::string unsupport;
    std::string vary;
    std::string expires;
    std::string lastModified;

    std::string _x_Cache_Control;
    std::string _x_Accept_Retransmit;
    std::string _x_Accept_Dynamic_Rate;
    std::string _x_Dynamic_Rate;
    std::string _x_Support_Unicast;
    std::string _x_PlayInfo;
    std::string _x_Play_Control;
    std::string _x_Vod_Url;
    std::string _str_Public;
    std::string _x_Vod;

private:

    int parseLine(const std::string& data);/**/
    int packetLine(void);/**/
    void RtspHTTPCommonInit(void);;/**/
    
};

#endif //head
