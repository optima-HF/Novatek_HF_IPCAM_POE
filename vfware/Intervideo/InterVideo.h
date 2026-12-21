/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: InterVideo.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifdef __INTERVIDEO_

#ifdef WIN32
  #pragma warning( disable : 4786)
#endif

#ifndef _INTERVIDEO_H
#define _INTERVIDEO_H

#include "System/BaseTypedef.h"
#include "System/Object.h"

class CInterVideo  : public CObject
{
public:
    PATTERN_SINGLETON_DECLARE(CInterVideo);

    // start
    int Start(const int argc, char *argv[]);
    // stop
    int Stop(const int argc, char *argv[]);

    int Restart(const int argc, char *argv[]);
    int Exit(const int argc, char *argv[]);
    int Shutdown(const int argc, char *argv[]);

    int OnConsoleInter(int argc, char **argv);

private:
    CInterVideo();
    virtual ~CInterVideo();

};

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#define g_InterVideo (*CInterVideo::instance())

/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

#endif // _INTERVIDEO_H

#endif

