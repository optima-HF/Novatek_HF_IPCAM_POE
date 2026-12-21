/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: NetCore.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//       NetCore.h
//        : 

//                               
//
#ifndef __NET_CORE_H__
#define __NET_CORE_H__

#ifndef WIN32    
#include <time.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#endif

#include "ez_libs/ez_socket/ez_socket.h"
#include "System/BaseTypedef.h"
#include "System/DVRDEF.H"

#ifndef IO_MAX
#define    IO_MAX        (1024*50)//16384        /* Max request size        */
#endif /* IO_MAX */

//-----------------------------------------------------------------------------
// Forward declare and defines
//-----------------------------------------------------------------------------

struct conn;
class CaptureHelper;
class VodHelper;
class AudioHelper;
class PicHelper;
/*
* Net Core context
*/
struct NetCoreContext 
{
    time_t          start_time;        /* Start time */
    int             nactive;        /* # of connections now */
    unsigned int    nrequests;        /* Requests made */
    unsigned int    kb_in, kb_out;        /* IN/OUT traffic counters */
    struct conn    *connections;        /* List of connections */

    int        port;            /* Listening port */
};

#define MSG_FLAGS_MORE         0x01
#define PKT_FULL_FRAME          0x01

#define  NET_PRE_MALLOC_CNT 512
/* DVRIP preview (ACK_CHAN_MONIT): cap queued bytes; drop oldest when exceeded (128MB-class devices). */
#define  NET_MONIT_QUEUE_MAX_BYTES  (256U * 1024U)
//-----------------------------------------------------------------------------
// type declare
//-----------------------------------------------------------------------------
typedef struct tagMsgHdr {
    void *buf;
    size_t buf_len;
    void (*callback)(const struct tagMsgHdr *);
    unsigned short msg_flags;
    void *context;
    void *msgAddr;
    struct timeval timestamp;    /*  */
    struct tagMsgHdr *next;
    int malloc_flags;  //0 :system malloc  1: my malloc_main
    int msgCmd;
    int chn;
    int iFrameFlag ;
} msghdr_t;

//----------------------------------------------------------------
//Malloc Unit
//-----------------------------------------------------------------------

#define msgbufsize sizeof(msghdr_t)

typedef struct tagPreMallocNode{
    
       void *pMallocNode;
    tagPreMallocNode *pNext;
}PreMallocNode_t;


typedef struct tagMsgHdrMalloc{
    msghdr_t msg;
    char buf[72];//72+msgbufsize+8 = 128128*8=1024
    tagMsgHdrMalloc *pre;
    tagMsgHdrMalloc *next;
}msghdrmalloc_t;

#define msgbufunit sizeof(msghdrmalloc_t)-8

typedef enum{
    malloc_msg = 1,
    malloc_malloc,
}enum_malloc_method;

/*
 * Connection descriptor
 */
typedef void (*shttpd_watch_t)(struct conn *);

/*
 * Unified socket address
 */
struct usa {
    socklen_t len;
    union {
        struct sockaddr    sa;
        struct sockaddr_in sin;
    } u;
};

typedef struct NetCoreIO {
    int (*init)    (struct conn *);
    void (*fini)   (struct conn *);
    void (*process)(struct conn *);
    int port;    // tcp:  DEFAULT_NET_DVRIP_TCP_PORT ConfigNet.h TLS 
    int udp_port;//udp port:37778
    void *context;
} NetCoreIO_t;

/*
 * I/O buffer
 */
struct io {
    char    buf[IO_MAX*2];    /* Buffer        */
    int    done;                /* IO finished        */
    size_t    head;            /* Bytes read        */
    size_t    tail;            /* Bytes written    *//**/
};
#define    IO_SPACELEN(io)        (sizeof((io)->buf) - (io)->head - 1)  //100k-head - 1
#define    IO_DATALEN(io)        ((io)->head - (io)->tail)				//head-tail

enum 
{
    FLAG_FINISHED        =1,     /* Connection to be closed    */
    FLAG_SOCK_READABLE    =2,
    FLAG_SOCK_WRITABLE    =4,
    FLAG_SSLACCEPTED    =8,    /* SSL_accept() succeeded    */
    FLAG_ALWAYS_READY    =16    ,/* Local channel always ready for IO */
    /*  TLS (0x14-0x17) do_ssl_handshake  MSG_PEEK */
    FLAG_TLS_PREAMBLE_OK  = 32,
    FLAG_IO_READY       = (FLAG_SOCK_WRITABLE | FLAG_SOCK_READABLE)
};

typedef struct tagNetQueue
{
    msghdr_t         *head;        /*  */
    msghdr_t         *tail;        /*  */
    struct timeval startTime;    /*  */
    struct timeval endTime;      /*  */
    unsigned long  totalSize;   /*  */
    int SocketSendFailFlag;    //!<, 
                        //!
                        //!, dsp
                        //!
    int SocketSendFailCnt;
    struct timeval SocetSendSleepTime;//!<
    int            CurrentDspRate;

} NetQueue_t;

typedef struct tagNode
{
    void *pMallocAddress;
    tagMsgHdrMalloc         *head;        /* buf head*/
    tagMsgHdrMalloc         *cur;        /* free head*/
    tagMsgHdrMalloc         *tail;        /* buf tail*/
    int nodeuse;                        /**/
    int buf_size;                       /**/
} Node_t;

//
struct tagNetSTtateMonitor 
{
    int ch_no;                  //
    int ch_no_func[N_SYS_CH+1]; // 0  1  2  , 3 add by 
};
enum monitorFunc
{
    NOUSE=0, //0 
    MONITOR, //1  
    DOWNLOAD,//2  
    PLAYBACK,//3  
    PREVIEW  //4 
     
};
struct conn 
{
    struct conn    *next;                	/* Connections chain        */
    struct NetCoreContext *ctx;        		/* NetCoreContext this conn belongs to */
    struct usa    sa;                    	/* Remote Connection socket address    */
    time_t        birth;                	/* Creation time        */
    int           sock;                		/* Listening socket Connection socket       */
  
    int           MultiSock[N_SYS_CH+1 ];	/* */
											/*MultiSock[2]N_SYS_CH=1 */
    
    shttpd_watch_t    watch;            	/* IO readiness() callback    */
    void        *watch_data;        		/* Callback data        */
    struct io    remote;                	/* Remote IO buffer        */
    
    NetQueue_t  TransferQueue;  			/**/ //!
    NetQueue_t  DataTransferQueue[N_SYS_CH+2];        /*             */
    Node_t      NodeFree;

    void (*fini)(struct conn *);    		/*   */
    int (*init)(struct conn *);        		/* */
    volatile unsigned int    flags;         /* Flags            */
    void *context;                          /* connNetCoreIO this conn belongs toconnCUser*/
    void *hMutex;                           /*  */
    void *pSsl;                            /* OpenSSL SSL* TLS / */
    NetCoreIO_t *pTlsListenIo;            /* ConfigNet.h TCP_USE_TLS_ENABLE  listen  NetCoreIO init / fini */
    
    unsigned long ulConnSequenceFlag;		/**/
    int iSubConnChn;    					//!
    int iSubConnType;    					//!1--, 2--, 3--, 4--
    int iSubConnFlag;
    int iChangMainToExtraFlag;
    int iSocketSendFlag;        			//!,, , ,1
    unsigned char *pTlsWrBuf; /* SSL_write retry, same ptr/len */
    int iTlsWrLen;
    int iTlsWrNeedAdvance;

    int iSocketNeedChgFlag;					/*SENDBUFFER*/
    int iExtraCfgChangFlag;					//!
    int iClientFlag;    					//!,1,,0--
    int iRecDownNormalEndFlag;
    volatile int iOnlineFlag;

    uint64 iUserBookAlarm;					//
    
    struct tagNetSTtateMonitor netSTtateMonitor;

    CaptureHelper* pCapture;
    AudioHelper* pAudio;
    VodHelper* pVod;
	//PicHelper*	  pPic;
    //
    bool bVodFlag;
    int iVodChn;
	
    int iUpPicMsk;	    //
    bool bUpPicFlag;  //
    bool bSend;   	// 
	//int iBellFlag;
};


//-----------------------------------------------------------------------------
// function declare
//-----------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
#endif

void   NetDelSubUser(struct conn *c);
int NetOperateSubConn(struct conn *c,int iType,int iChn,unsigned long ulSequencFlag);

 int NetInsertDataToQueue(struct conn *c, msghdr_t *msg);
// 

int DvrNetSendMsg(struct conn *c, msghdr_t *msg);
int DvrNetSendChain(struct conn *c, msghdr_t *chain);


void NetCorePoll(struct NetCoreContext *ctx, int milliseconds);

struct NetCoreContext * NetCoreInit(int argc, char *argv[]);
void   NetCoreFini(struct NetCoreContext *ctx);
int    NetCoreOpenPort(int port);
int    NetCoreRecv(struct conn *c);

int NetCoreAddHandler(struct NetCoreContext *ctx, NetCoreIO_t *io);


int NetDvrSendOtherQueue(struct conn *c,int iChn, int iType);
int NetDvrSendQueue(struct conn *c,int iChn, int iType);

int NetDvrFreeQueueData(struct conn *c,int cmd,int chn,int flag);
int NetQueueOverLimit(struct conn *c);
void *malloc_manager(struct conn *c, size_t nBytes,enum_malloc_method flag);
void free_manager(struct conn *c, void *ptr,enum_malloc_method flag);
#ifdef __cplusplus
}
#endif

#endif

