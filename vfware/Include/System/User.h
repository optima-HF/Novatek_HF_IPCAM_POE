/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: User.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __UGM_USER_H__
#define __UGM_USER_H__

#include "Object.h"
#include "System/Types.h"
#include "APIs/System.h"
#include <string>
#include <list>

class CUserManager;

enum PasswordEncrypt
{
	needEncrypt,		// 
	NoEncrypt,		// 
};
#if defined(LOCK_REMOTE_USER)
typedef struct
{
	unsigned char userName[8]; //7
	unsigned int iTryLockNum;
	unsigned int lastLockTime;
}LOCKUSER;
#endif

class CUser
{
public:
	enum ErrorNo
	{
		noError = 0,
		notLoginYet = -1,
		passwordNotValid = -2,
		userNotValid = -4,
		hasBeenLocked = -5,
		inBlackList = -6,
		hasBeenUsed = -7,
	};

	PATTERN_SINGLETON_DECLARE(CUser);

	/// 
	CUser();

	/// 
	virtual ~CUser();

	/// 
	bool valid();

	/// 
	/// \param [in] name 
	/// \param [in] passwd 
	/// \param [in] type "GUI""Console", "DVRIP-Web", "DVRIP-Upgrade"<<AuthorityList.doc>>
	/// \param [in] flag 
	/// \param [in] address 192.168.0.2 
	/// \return 
	bool login(const std::string &name, const std::string &passwd, const std::string &type, PasswordEncrypt flag = needEncrypt,  const std::string address = "");

	/// 
	bool logout();

	/// 
	const std::string &getName() const;

	/// 
	const std::string &getType() const;

	/// 
	const std::string &getAddress() const;

	/// 
	const SYSTEM_TIME &getLoginTime() const;
	/// ID
	int getId() const;

	/// 
	bool isValidAuthority(const char *auth) const;

	/// 
	int getErrorNo();
	bool isSupper();

	///
	bool getSuperPwd(char *passWd, int length);
	
	///
	bool isSuperPwdValid(const std::string &name,const std::string &passwd);
#ifdef LOCK_REMOTE_USER
	///
	int getUserLockStatus(const std::string& user);

	///
	int unlockUser(const std::string& user);
#endif

private:

	// ,
	CUser(CUser &);

	// 
	void clear();


private:
	CUserManager	*m_userManager;
	int				m_locked;		// 
	ulong			m_lockTime;		// ms
	int				m_tryLockNum;	// 
	int				m_userId;		// ID
	SYSTEM_TIME		m_loginTime;		//
	bool			m_valid;
	int				m_errorNo;		// 
	std::string 	m_userName;	
	std::string 	m_userPasswd;	
	std::string 	m_loginType;
	PasswordEncrypt m_passwordFlag;
	std::string 	m_loginAddress;
	static int 		sm_maxUserId;
	bool			m_Supper;
#ifdef LOCK_REMOTE_USER
	static std::list<LOCKUSER *>  m_locklist;
#endif
	
};

#define g_localUser (*CUser::instance())

#endif
