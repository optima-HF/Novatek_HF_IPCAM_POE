#ifndef __CONFIG_PLAY__
#define __CONFIG_PLAY__

#include "ConfigBase.h"
#include "APIs/Play.h"

#define CHANNEL 16 //

//!
typedef struct tagCONFIG_PLAY
{
	//!	[0, 16]
	int iChannels;
	//!	[]
	int iVolume[CHANNEL];
	//!
	int iSearchMask;
	//!
	VD_BOOL bContinue;			
} CONFIG_PLAY;

typedef TConfig<CONFIG_PLAY, 1, 4> CConfigPlay;


#endif //__CONFIG_PLAY__

