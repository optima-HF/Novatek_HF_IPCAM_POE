
#ifndef _CCAPTURE_H_
#define _CCAPTURE_H_

#if 0 //deleted by sunlianbo
#include "Media/ICapture.h"
#include "MultiTask/Mutex.h"
#include <map>


/// 
class CCaptureObjectManager : public CObject
{
	class CaptureDouble
	{
	public:
		CaptureDouble(LOGIC_CHN channel)
		{
			pDev = NULL;
			pNet = NULL;
			m_local_channel = channel;
			m_analog_chn = -1;
			m_digital_chn = -1;
		}

		ICapture* GetCapture( ENUM_CHANNEL_TYPE type );
		//!0-
		int Create(ENUM_CHANNEL_TYPE type, int chn);
	protected:
		ICapture* pDev;
		ANALOG_CHN m_analog_chn;

		ICapture* pNet;
		DIGITAL_CHN m_digital_chn;

		LOGIC_CHN m_local_channel;
	};
	typedef std::map<LOGIC_CHN, CaptureDouble*> MAP_ICAPTUER;	///< 
	
public:
	PATTERN_SINGLETON_DECLARE(CCaptureObjectManager);

	CCaptureObjectManager();

	//!
	~CCaptureObjectManager();
	
	int Start(void);
	int Stop(void);

	/// 
	/// \param[in] iChannel 
	/// \return 
	ICapture* getCaptureObject(int iChannel);

private:

	void  ChangeRecMod(int iChannel, ENUM_CHANNEL_TYPE type);	
private:	
	CMutex			m_CaptureChangedMutex;		///< 
	MAP_ICAPTUER	m_mapCapture;				///< 

	ICaptureManager* m_pCaptureM;
};

/**
 * \brief : 98 16 4
 */
class CVisiondigiProductAnalog16 : public ICaptureManager
{
	friend class ICaptureManager;

private:
	virtual void CreateProduct();
	CVisiondigiProductAnalog16() {}
	~CVisiondigiProductAnalog16() {}
};
#endif

#endif//_CCAPTURE_H_

