/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: UserManager.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __USER_MANAGER_H__
#define __USER_MANAGER_H__

#include "User.h"
#include "Configs/ConfigBase.h"
#include "Configs/ConfigNet.h"
#include "System/Object.h"
#include <string>
#include "AuxLibs/Zlib/zlib.h"
#include <fstream>
#include <crypt.h>



class CFile;

#define DEFAULT_USERNAME	"admin"
#define DEFAULT_PASSWORD	"admin123"
#define DEFAULT_USER_USER_LOCAL		"admin"
#define DEFAULT_USER_USER_LOCAL_PWD	"admin123"

#define DEFAULT_MD5PADDING	"wjaipcam"

#define SYS_MAX_USERNAME_LEN 64
#define SYS_MAX_PASSWD_LEN 64
#define SYS_MIN_STRONG_PASSWD_LEN 8
#define SYS_MAX_GROUPNAME_LEN 6

#define AUTHORITY_STRING_LEN 32	//added by wyf on 091209

enum EnUGMErrorno
{
	eue_NoneError = 0 ,   /*  */
	eue_InputNotValid=1 ,   /*  */
	eue_IndexOverlap=2 , 		 /*  */
	eue_ObjectNone=3,			/*, */
	eue_ObjectNotValid=4, /* */
	eue_ObjectInUse=5,	/* ,*/
	/* 
	* () 
	*/
	eue_SubsetOverlap = 6,
	eue_SaveCfgError = 7,		/*  */
	eue_PwdNotValid = 8,		/* */
	eue_PwdNotMatch = 9,		/*  */
	eue_ReservedAccount = 10,		/*  */
};

class CUserManager : public CObject
{
public:
	PATTERN_SINGLETON_DECLARE(CUserManager);

	/// 
	/// \param [in] versionMajor 
	/// \param [in] versionMinor 
	/// \param [in] config1 
	/// \param [in] config2 
	/// \param [in] customConfig 
	/// \param [in] adminAuthList 
	/// \param [in] adminAuthNum 
	/// \param [in] userAuthList 
	/// \param [in] userAuthList 
	static void config(int versionMajor, int versionMinor, const std::string &config1, const std::string &config2, const std::string &customConfig,
				char adminAuthList[][AUTHORITY_STRING_LEN], int adminAuthNum, 
				char userAhthList[][AUTHORITY_STRING_LEN], int userAuthNum);//modified by wyf on 091209

	/// 
	CUserManager();

	/// 
	~CUserManager();

	/// 
	bool start();

	/// 
	const CConfigTable& getAuthorityList() const;

	/// 
	/// \param [in] group , <<AuthorityList.doc>>
	bool addGroup(const CConfigTable &group);

	/// 
	/// \param [in] name 
	bool delGroup(const std::string &name);

	/// 
	/// \param [in] name 
	/// \param [in] newGroup , <<AuthorityList.doc>>
	bool modGroup(const std::string &name, const CConfigTable &newGroup);

	/// 
	/// \param [in] name 
	/// \param [out] group ,<<AuthorityList.doc>>
	bool getGroup(const std::string &name, CConfigTable &group);

	/// 
	/// \return , <<AuthorityList.doc>>
	bool getGroupAll(CConfigTable &groups);

	/// 
	/// \param [in] curUser  
	/// \param [in] flag 
	bool addUser(const CConfigTable &curUser, PasswordEncrypt flag = needEncrypt);

	/// 
	/// \param [in] name 
	bool delUser(const std::string &name);

	/// 
	/// \param [in] name 
	/// \param [in] user , <<AuthorityList.doc>>
	/// \param [in] flag 
	bool modUser(const std::string &name, const CConfigTable &user, PasswordEncrypt flag = needEncrypt);
	
	/// sha512dropbearssh
    std::string sha512_crypt(const std::string& input, const std::string& salt_part);
	/// linux
    bool write_shadow(const std::string& hash, const std::string& output_path);

	/// id
	/// \param [in] name 
	/// \param [in] passwd 
	/// \param [in] flag 
	bool modPassword(const std::string &name, const std::string &passwd, PasswordEncrypt flag = needEncrypt);

	///  Web  ASCII  SYS_MIN_STRONG_PASSWD_LENSYS_MAX_PASSWD_LEN ASCII
	bool isPasswordPolicyStrong(const std::string &plainPwd);

	/// 
	/// \param [in] name 
	/// \param [out] user , <<AuthorityList.doc>>
	bool getUser(const std::string &name, CConfigTable &user);

	/// , <<AuthorityList.doc>>
	/// \return 
	bool getUserAll(CConfigTable &users);
	
      /// 
      bool setDefaultPwd();
    
	/// 
	bool setDefault();
	
	/// 
	bool saveFile();

	/// 
	bool isReservedUser(const std::string& userName);

	/// 
	bool isDefaultUser(const std::string& userName);

	/// 
	/// \param [in] name 
	/// \param [in] passwd 
	/// \param [in] flag 
	/// \param [in] superPwdValid 
	bool isPasswdValid(const std::string &name, const std::string &passwd,	PasswordEncrypt flag = needEncrypt,  bool superPwdValid = false);

	/// ID
	std::vector<int> getActiveUserIdList();

	/// 
	CUser* getActiveUser(int id);

	/// 
	CUser* getActiveUser(const std::string &userName);

	/// GetActiveUser
	void releaseActiveUser(CUser* user);

	// 
	void onAccessFilter(CConfigNetIPFilter& xchg, int& ret);

	/// 
	bool isAllowedAddress(const std::string &address);

	/// 
	void setLastError(int error);

	/// 
	int getLastError() const;

public:
	/// 
	/// return true false
	bool getLockState(ulong& times);

	/// 
	bool setLockState(bool bLock);
	
	/// ms
	int getLockPeriod() const;

	/// 
	int getTryLoginTimes() const;

	/// 
	bool addActiveUser(CUser* user);

	/// 
	bool removeActiveUser(CUser* user);

	/// 
	bool isUserLogined(const std::string& userName);

	/// 
	bool isUserSharable(const std::string& userName);

	/// 
	bool isGroupInUse(const std::string &userName);

	/// 
	bool hasAuthorityOf(const std::string &userName, const char* auth);

	/// 
	int findUser(const std::string &userName);

	/// 
	int findGroup(const std::string &groupName);

	/// 
	int onConsole(int argc, char ** argv);

	/// tableauthority
	static bool eraseAuthority(CConfigTable &table, const std::string &authority);
    
    /*! 
      *  type true:  DES + Base64 
      *  type false:  inStr  "GCM:"  "AES:"  DES + Base64 
      * \return : <=0, /
    */
    int WJA_Superencipherment(char *inStr, char *outStr, bool type = true); 

private:

//	bool loadFile(const char *filePath, std::string &input);
	VD_BOOL readConfig(const char* chPath, std::string& input);

	bool IsChildVector(const CConfigTable &ChildVec, const CConfigTable &Vec);
	
private:
	typedef std::map<int, CUser *> UserMap;
	bool			m_bUserLocked;		/// 	
	ulong			m_uLockTime;		// ms
	int				m_lockPeriod;
	int				m_tryLoginTime;
	CMutex			m_mutex;
	UserMap			m_activeUsers;	
	CConfigTable	m_configAll;		// Json
	int				m_errorNo;
	std::string		m_stream;			// Json
	gzFile			m_fileConfig;
    
	CConfigTable	m_configAccessFilter;
	static CConfigTable sm_adminAuthorityList;
	static CConfigTable sm_userAurthorityList;
	static int	sm_versionMajor;
	static int	sm_versionMinor;
	static std::string sm_firstFilePath;
	static std::string sm_secondFilePath;
	static std::string sm_customFilePath;
};

#define g_userManager (*CUserManager::instance())
#endif
