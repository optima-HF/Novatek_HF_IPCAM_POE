/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ConfigBase.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __CONFIG_BASE__
#define __CONFIG_BASE__

#include "MultiTask/Guard.h"
#include "System/Signals.h"
#include "System/DVRDEF.H"
#include "AuxLibs/Json/json.h"

typedef struct tagENUM_MAP
{
	const char* name;
	int value;
}
ENUM_MAP;

class CConfigExchange;

class CConfigKey
{
	friend class CConfigExchange;
public:
	CConfigKey(int index)
	{
		m_kind = kindIndex;
		m_value.index = index;
	};

	CConfigKey(const char* name)
	{
		m_kind = kindName;
		m_value.name = name;
	};

private:
	enum Kind
	{
		kindNone = 0,
		kindIndex,
		kindName
	}m_kind;

	union
	{
		int index;
		const char *name;
	}m_value;
};

typedef Json::Value CConfigTable;
typedef Json::Reader CConfigReader;

typedef TSignal2<CConfigExchange &, int &> TCONFIG_SIGNAL;
typedef TCONFIG_SIGNAL::SigProc TCONFIG_PROC;

//
enum CONFIG_APPLY_RET
{
	CONFIG_APPLY_OK = 0,					// 
	CONFIG_APPLY_RESTART = 0x00000001,		// 
	CONFIG_APPLY_REBOOT = 0x00000002,		// 
	CONFIG_APPLY_FILE_ERROR = 0x00000004,	// 
	CONFIG_APPLY_CAPS_ERROR = 0x00000008,	// 
	CONFIG_APPLY_GATEWAY_ERROR = 0x00000010,//,
	CONFIG_APPLY_VALIT_ERROR = 0x00000020,	/*!<  */
	CONFIG_APPLY_NOT_EXSIST = 0x00000040,	/*!<  */
	CONFIG_APPLY_NOT_SAVE = 0x00000080,		// 
	CONFIG_APPLY_DELAY_SAVE = 0x00000100,	//..0x180 by wangq 20070726	
	CONFIG_APPLY_CFG_REBOOT = 0x00000200,	//added by wyf on 20101008
}; 

class CConfigExchange
{
public:
	typedef enum tagCONFIG_STATE
	{
		CS_SAVING = 0,
		CS_LOADING,
		CS_VALIDATING,
		CS_DEFAUTING,
	} CONFIG_STATE;

public:
	CConfigExchange(int n, int& used, intptr_t id, TCONFIG_SIGNAL& sig);

	//
	void setValidity(VD_BOOL bValid);
	VD_BOOL getValidity();
	CONFIG_STATE getState() const;
	void setState(CONFIG_STATE state);

	//
	void exchange(CConfigTable& table, CConfigKey key, int& value, int scope, int dflt, ENUM_MAP* map);
	void exchange(CConfigTable& table, CConfigKey key, int& value, int min, int max, int dflt, ENUM_MAP* map);
	void exchange(CConfigTable& table, CConfigKey key, short& value, short min, short max, short dflt, ENUM_MAP* map);
	void exchange(CConfigTable& table, CConfigKey key, int& value, int min, int max, int dflt);
	void exchange(CConfigTable& table, CConfigKey key, unsigned char& value, unsigned char min, unsigned char max, unsigned char dflt);

	//
	void exchange(CConfigTable& table, CConfigKey key, std::string& value, const std::string& scope, const std::string& dflt);
	void exchange(CConfigTable& table, CConfigKey key, std::string& value, const std::string& dflt);
	void exchange(CConfigTable& table, CConfigKey key, char* value, const char* scope, const char* dflt);
	void exchange(CConfigTable& table, CConfigKey key, char* value, const char* dflt);

	//
	void exchange(CConfigTable& table, CConfigKey key, VD_BOOL& value, VD_BOOL dflt);

    //double zmyadd
    void exchange(CConfigTable& table, CConfigKey key, double& value, double min, double max, double dflt);

	//16
	void exchange(CConfigTable& table, CConfigKey key, uint& value, uint dflt);

	void exchange(CConfigTable& table, CConfigKey key, unsigned short& value, unsigned short min, unsigned short max, unsigned short dflt);
	void exchange(CConfigTable& table, CConfigKey key, unsigned short& value, unsigned short dflt);
    void exchange(CConfigTable& table, CConfigKey key, bool& value, bool dflt);

	void exchange(CConfigTable& table, CConfigKey key, unsigned int & value, unsigned int min, unsigned int max, unsigned int dflt);


public:
	//
	void recall(int index = -1);

	//
	VD_BOOL validate(int index = -1);

	//
	void update(int index = -1);

	//CONFIG_APPLY_RET
	int commit(const char* user = NULL, int index = -1, int retInitial = CONFIG_APPLY_DELAY_SAVE);

	// 
	void setTable(CConfigTable& table);

	// 
	void getTable(CConfigTable& table);

	// 
	int attach(CObject * pObj, TCONFIG_PROC pProc);

	// 
	int detach(CObject * pObj, TCONFIG_PROC pProc);

	// commit
	const char* getUser();

	// 
	int getID();

	// 
	void setUsed(int used);

	// 
	int getUsed();

	// 
	int getNumber();

private:// 
	virtual void exchangeTable(CConfigTable& table, int index) = 0;
	virtual void copy(int index, VD_BOOL save) = 0;
	virtual VD_BOOL equal(int index) = 0;

private:
	const char* getValue(CConfigTable& table, CConfigKey key, const char* dflt);
	int getValue(CConfigTable& table, CConfigKey key, int dflt);
	bool getValue(CConfigTable& table, CConfigKey key, bool dflt);	
	double getValue(CConfigTable& table, CConfigKey key, double dflt); //zmyadd
	CConfigTable& getValue(CConfigTable& table, CConfigKey key);
	
private:
	static	CMutex m_mutex;
	static const char* m_strUser;
	CONFIG_STATE m_iState;
	VD_BOOL m_bValid;
	int m_eleNumber;
	int m_eleUsed;			/*! 
							setUsed
							getUsedsetUsedgetUsed
							setUsedcommit*/
	int& m_eleUsedLatest;	//
	intptr_t m_id;
	TCONFIG_SIGNAL& m_sigRef;
};

//T 
template <class T> void exchangeTable(CConfigExchange& xchg, CConfigTable& table, T& config, int index, int app);

//T 
//number 
//observers 
//appInstance 3
//As void, 
template <class T, int number, int observers, int appInstance = 0, class As = void> class TConfig : public CConfigExchange
{
public:
	TConfig():CConfigExchange(number, m_used, (intptr_t)m_latest, m_sigConfig)
	{
	}
	virtual ~TConfig()
	{
	}

	// 
	inline static const T& getLatest(int index = 0)
	{
		return m_latest[index];
	}

	// 
	inline T& getConfig(int index = 0)
	{
		return m_config[index];
	}

	// 
	inline T& operator[](int index)
	{
		return m_config[index];
	}

	// 
	static inline int attach(CObject * pObj, TCONFIG_PROC pProc)
	{
		return m_sigConfig.Attach(pObj, pProc);
	}

	// 
	static inline int detach(CObject * pObj, TCONFIG_PROC pProc)
	{
		return m_sigConfig.Detach(pObj, pProc);
	}

	// , 
	void exchangeTable(CConfigTable& table, int index)
	{
		::exchangeTable(*(CConfigExchange*)this, table, getConfig(index), index, appInstance);
	}

	void copy(int index, VD_BOOL save)
	{
		if(save)
		{
			m_latest[index] = m_config[index];
		}
		else
		{
			m_config[index] = m_latest[index];
		}
	}

	inline VD_BOOL equal(const T* x, const T* y)
	{
		return (*x == *y);
	}

	inline VD_BOOL equal(const void * x, const void * y)
	{
		return (memcmp(x, y, sizeof(T)) == 0);
	}

	VD_BOOL equal(int index)
	{
		return equal((As*)&m_latest[index], (As*)&m_config[index]);
	}

private:
	static TCONFIG_SIGNAL m_sigConfig;
	static T m_latest[number];
	T m_config[number];
	static int m_used;
};

template<class T, int number, int observers, int appInstance, class As>
T TConfig<T, number, observers, appInstance, As>::m_latest[];

template<class T, int number, int observers, int appInstance, class As>
TCONFIG_SIGNAL TConfig<T, number, observers, appInstance, As>::m_sigConfig(observers);

template<class T, int number, int observers, int appInstance, class As>
int TConfig<T, number, observers, appInstance, As>::m_used = number;

#endif //__CONFIG_BASE__
