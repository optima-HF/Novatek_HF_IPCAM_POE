#ifndef __VD_HTTP_H__
#define __VD_HTTP_H__
/*
* Copyright (c) 2007, visiondigi
* All rights reserved.
*
* VD_HTTP.cpp
* 
* HTTP
HTTPHTTPRTSPSIP
HTTPparseLine
packetLine

HTTP PDU
HTTPHTTPCommonHTTPRequest
HTTPResponse
*
* 1.0
* zdx
* 20091223
* RTSPSIP
*/

#include "HttpProtocol.h"
#include <assert.h>
#include <list>
#include <string>
typedef std::list<std::string> StrList;

namespace
{
    ///////////////////////////////////////////////////////////////////
    ///
#define PARSE_HEAD_FIELD(line, dst, tagStr)                         \
    else if ( (fieldBegin = line.find(tagStr))                          \
    != std::string::npos)                                           \
    {                                                                   \
        fieldBegin = line.find_first_of(':', fieldBegin);               \
        fieldBegin = line.find_first_not_of(" ", fieldBegin + 1);       \
        if (fieldBegin != std::string::npos)                            \
        {                                                               \
            dst.assign(line, fieldBegin, line.size() - fieldBegin);  \
        }                                                               \
    }

#define PARSE_HEAD_VIA_FIELD(line, dst, tagStr)                         \
    else if ( (fieldBegin = line.find(tagStr))                          \
        != std::string::npos)                                           \
    {                                                                   \
        fieldBegin = line.find_first_of(':', fieldBegin);               \
        fieldBegin = line.find_first_not_of(" ", fieldBegin + 1);       \
        if (fieldBegin != std::string::npos)                            \
        {                                                               \
            dst.assign(line, fieldBegin, line.size() - fieldBegin);  \
            viaList.push_back(dst);                                        \
        }                                                               \
    }

#define  PARSE_HEAD_FIELD_INT(line, dst, tagStr)                        \
    else if ( (fieldBegin = line.find(tagStr))                          \
        != std::string::npos)                                       \
    {                                                                   \
        fieldBegin = line.find_first_of(':', fieldBegin);               \
        if (fieldBegin != std::string::npos)                            \
        {                                                               \
            fieldBegin += 1;                                            \
            dst = strtol(line.c_str() + fieldBegin,NULL,10);                      \
        }                                                               \
    }


#define PACKET_HEAD_FIELD_STR(var, title)                        \
    if (var.size() > 0)                                            \
    {                                                            \
        assert(var.size() + sizeof(title) + 3 < sizeof(str));   \
        memset(str, 0, sizeof(str));                            \
        snprintf(str,sizeof(str)-1, "%s: %s\r\n", title, var.c_str());         \
        _buffer    += str;                                            \
    }

#define PACKET_HEAD_FIELD_INT(var, title)                        \
    if (var > 0)                                                \
    {                                                            \
        assert(sizeof(title) + 15 < sizeof(str));               \
        memset(str, 0, sizeof(str));                            \
        snprintf(str,sizeof(str)-1, "%s: %d\r\n", title, var);                 \
        _buffer += str;                                            \
    }

}

namespace CommonLib
{
    class HTTPCommon
    {
    public:
        //HTTPCommon::HTTPCommon(MSG_TYPE enType);
        HTTPCommon(MSG_TYPE enType);

        virtual ~HTTPCommon(void);

        /**  */
        int fromStream(std::string data);
        const char* toStream(void);

        /**  */
        RET_CODE GetLastError()const{return errcode;}

        /**  */
        const char* getBody(void);
        /**  */
        int setBody(const char* body, int len);

        /**  */
        const char* getString(void);
        /**  */
        size_t getLength();

        /**  */
        MSG_TYPE getType(void);    //Request or Response
        PROTOCOL_TYPE getProtocol(void);    //SIP or HTTP or RTSP
        void setProtocol(PROTOCOL_TYPE type);
 
    private:
        /** , */
        virtual RET_CODE preParse();

        void reset(void);
    protected:
        /**  */
        RET_CODE    errcode;

    public:
        std::string method;
        int contentType;
        size_t contentLength;
        std::string url;
        std::string contentTypeString;
        std::string accept;
        std::string require;
        std::string userAgent;
        std::string host;

        int result; /* result*/
        std::string message;
    protected:
        ///< Internal buffer
        std::string _body;
        std::string _buffer;

        MSG_TYPE      _reqOrRep;
        PROTOCOL_TYPE _protocol;

    protected:
        
        virtual RET_CODE parseReqHead(const std::string& data);
        virtual RET_CODE parseRspHead(const std::string& data);
        virtual RET_CODE packetReqHead(void);
        virtual RET_CODE packetRspHead(void);

        RET_CODE packetHead(void);
        RET_CODE parseHead(const std::string& data);
        RET_CODE parseCommon(const std::string& data);
        RET_CODE packetCommon(void);

        virtual int parseLine(const std::string& data)=0;/**/
        virtual int packetLine(void)=0;/**/
    };
}

#endif //head
