/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ZipFile.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __ZIP_FILE_H__
#define __ZIP_FILE_H__

#include "System/File.h"

/// \class CZipFile
/// \brief 
class CZipFile : public CFile
{
	typedef struct gzFile_s *gzFile;

public:

	/// 
	CZipFile();

	/// 
	virtual ~CZipFile();

	/// 0modeAppend
	/// \param [in] pFileName 
	/// \param [in] dwFlags modeReadWrite
	/// \retval true  
	/// \retval false  
	virtual bool Open(const char* pFileName, unsigned int dwFlags = modeReadWrite);

	/// 
	virtual void Close();

	/// 
	/// \param [out] pBuffer 
	/// \param [in] dwCount 
	/// \retval >0  
	/// \retval <=0 
	virtual unsigned int Read(void *pBuffer, unsigned int dwCount);

	/// 
	/// \param [out] pBuffer 
	/// \param [in] dwCount 
	/// \retval >0  
	/// \retval <=0 
	virtual unsigned int Write(void *pBuffer, unsigned int dwCount);

	/// 
	virtual void Flush();

	/// 
	/// \param [in] lOff 
	/// \param [in] nFrom lOff+nFrom
	/// \return 
	virtual unsigned int Seek(long lOff, unsigned int nFrom);

	/// 
	virtual unsigned int GetPosition();

	/// 
	virtual unsigned int GetLength();

	/// 
	/// \param [out] s 
	/// \param [in] size 
	/// \retval NULL  
	/// \retval !NULL  
	virtual char * Gets(char *s, int size);

	/// 
	/// \param [in] s 
	/// \return  
	virtual int Puts(const char *s);

	/// 
	virtual bool IsOpened();

private:

	gzFile	m_fp;
};

#endif //__ZIP_FILE_H__

