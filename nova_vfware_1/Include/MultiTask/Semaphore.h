
#ifndef __SEMAPHORE_H__
#define __SEMAPHORE_H__

#include <assert.h>
#include "APIs/Semaphore.h"
#include "APIs/System.h"

class CSemaphore
{
public:
	inline CSemaphore(uint dwInitialCount = 0)
		:m_hSemphore(0)
	{
		SemaphoreCreate(&m_hSemphore, dwInitialCount);
		VFASSERT(m_hSemphore);
	};
	inline ~CSemaphore()
	{
		VFASSERT(m_hSemphore);
		SemaphoreDestory(m_hSemphore);
	};
	inline int Pend()
	{
		VFASSERT(m_hSemphore);
		return SemaphorePend(m_hSemphore);
	};
	inline int Post()
	{
		VFASSERT(m_hSemphore);
		return SemaphorePost(m_hSemphore);
	};
protected:
private:
	VD_HANDLE m_hSemphore;
};


#endif //__SEMAPHORE_H__
//
// End of "$Id: Semaphore.h 6920 2007-01-26 02:54:59Z ren_xusheng $"
//
