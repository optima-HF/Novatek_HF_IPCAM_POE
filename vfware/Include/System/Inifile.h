/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Inifile.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

//
// Inifile.h
//


#ifndef Inifile_H
#define Inifile_H


#include <stdio.h>
#include <string>
#include "MultiTask/Mutex.h"



#define DefaultInifile \
	Inifile::defaultInifile

#define MAX_FILE_SIZE (5 * 1024)


/// Class Inifile
/// Reads and writes ini file
class Inifile
{
public:
	
	Inifile();
	
	virtual ~Inifile();
public:
		/// Reads "key" from ini file
	 int read_profile_string( const char *section, const char *key,char *value, 
	 int size,const char *file);
	 

	 	/// Write "key" to ini file
	 int write_profile_string(const char *section, const char *key,
					const char *value, const char *file);

// 		/// Singleton
// 	static Inifile& defaultInifile();
	
private:
	int load_ini_file(const char *file, char *buf,int *file_size);
//	int load_ini_file_w(const char *file, char *buf,int *file_size);
	int close_ini_file();
	
	int isnewline(char c);
	
	int isend(char c);
	
	int isleftbarce(char c);
	
	int isrightbrace(char c );
	
	int parse_file(const char *section, const char *key, const char *buf,int *sec_s,int *sec_e,
					  int *key_s,int *key_e, int *value_s, int *value_e);

private:
	mutable CMutex  _mutex;
	std::string m_FileName;
	char m_buf[MAX_FILE_SIZE];
	FILE *m_pFile;
	int m_Filesize;
};


#endif 

