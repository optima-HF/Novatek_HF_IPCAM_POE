//
//  "$Id: Console.h $"
//
//  Copyright (c)1992-2007, Shanghai VisionDigi Technology  CO.LTD.
//  All Rights Reserved.
//
//	Description:	
//	Revisions:		Year-Month-Day  SVN-Author  Modification
//

#ifndef __INTER_CONSOLE_H__
#define __INTER_CONSOLE_H__

#include "MultiTask/Timer.h"
#include "System/User.h"
#include "System/Function.h"
#include "System/ZxCCInterface.h"
#include <map>

#include <string>

#ifdef WIN32
	#include <io.h>
#else
	#include <unistd.h>
#endif

struct ConsoleArgInternal
{
	ConsoleArgInternal(int argc, char **argv)
	{
		m_argc = argc;
		m_argv = argv;
	}

	int		m_argc;		///<
	char**	m_argv;		///<

};

/// \brief 
class CConsoleArg
{
public:
	/// 
	/// \param argc 
	/// \param argv 
	CConsoleArg(int argc, char **argv);

	/// 
	~CConsoleArg();

	/// '-'
	///\return 
	char* getOptions();

	/// pos
	/// \param pos 
	/// \return , false
	char * GetArg(int pos);

	/// pos16
	/// \param pos 
	/// \return 
	int getHex(int pos);

	/// pos
	/// \param pos 
	/// \return 
	int getInt(int pos);

private:

	ConsoleArgInternal	*m_internal;
};


/// \brief 
/// 
class CConsole : public CThread
#ifdef DBG_PROXY
, public CICCInterface
#endif
{
public:
	/// 
	PATTERN_SINGLETON_DECLARE(CConsole);
	CConsole();
	~CConsole();

public:

	/// 
	/// int
	/// int
	/// char**
	typedef TFunction2<int, int, char **> Proc;

private:

	/// 
	enum State 
	{
		stateOff = 0,	///< 
		stateUserName,	///< 
		statePassword,	///< 
		stateRunning,	///< 
	};

	/// 
	struct Command 
	{
		Proc	proc;			///< 
		std::string	helpStr;		///< 
	};

	/// 
	typedef std::map<std::string, Command> CommandTable;

public:
	/// 
	bool Start(void);

	/// 
	bool Stop(void);

	/// 
	/// \param proc		
	/// \param cmdStr	
	/// \param helpStr	
	/// \return true ,false 
	bool registerCmd(Proc proc, const char *cmdStr, const char *helpStr);	

	/// 
	/// \param proc		
	/// \return true ,false 
	bool unregisterCmd(const char *cmdStr);

#ifdef DBG_PROXY
	//CICCInterface
	int OnCommand(CCmd &command);
#endif

private:
	void onLine(char* buf);
	void ThreadProc();
	void onPrintTimer(uint arg);
	int dumpCPUandPacket(uint arg);
	void setEcho(bool open);

private: /// built-in commands
	int onHelp(int argc, char ** argv);
	int onResource(int argc, char **argv);
	int onPacket(int argc, char **argv);
	int onBitRate(int argc, char **argv);
	int onReboot(int argc, char **argv);
	int onTime(int argc, char **argv);
	int onQuit(int argc, char **argv);
	int onShell(int argc, char **argv);
	int onTimer(int argc, char **argv);
	int onThread(int argc, char **argv);
	int onPartition(int argc, char **argv);
#if defined (SDK_3516)
	int onSwitchVideoOut(int argc, char **argv);
	int onSwitchProductType(int argc, char **argv);
#endif
	int OnAuth(int argc, char **argv);

private:
	int			m_iState;
	char		m_szUserName[32];
	int			m_iParams;		//
	char		m_dbParamTab[16][32];
	CommandTable	m_sDbgTbl;
	bool		m_bUsage;
	bool		m_bPacket;
	bool		m_bBitrate;
	CUser		m_cUgmUser;
	CTimer		m_Timer;
};
#define g_Console (*CConsole::instance())

#endif// __INTER_CONSOLE_H__
