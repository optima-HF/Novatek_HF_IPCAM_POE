#include "Devices/DevCapture.h"
#include "Devices/DevAudioIn.h"

class CHsdP2pAudio: public CObject
{
public:
	CHsdP2pAudio();
	~CHsdP2pAudio();

	bool Start(unsigned int in_dwUserData);
	bool Stop();

private:

	VD_INT32 StartAudioIn(int channel,unsigned int in_dwUserData);
	VD_INT32 StopAudioIn(int channel);

	VD_INT32 OnAudioData(int iChannel, CPacket *pPacket);

private:

	unsigned int	 		m_dwUserData;
	
	bool					m_AudioInInit;//
	char 					m_audioBuf[320];//G711
	int 					m_audioBufPos;//
};

