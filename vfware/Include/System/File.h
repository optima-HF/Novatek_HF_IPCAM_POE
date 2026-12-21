/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: File.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __FILE_H__
#define __FILE_H__

#include <string>
#ifdef WIN32
#include <io.h>
#endif

#ifdef __TCS__
#include <time.h>
#endif

#include "Types.h"

#if 0
#ifndef __XC_TYPES_H__
#define __XC_TYPES_H__

//////////////////////////////////////////////////////////////////////////
// base types definition
// compilers should be restricted to ensure the following equalities!
typedef signed char                schar;    ///< sizeof(uchar) == sizeof(schar) == sizeof(char) == 1
typedef unsigned char              uchar;    
typedef unsigned int               uint;    ///< sizeof(uint) == sizeof(int) == 4
typedef unsigned short             ushort;    ///< sizeof(ushort) == sizeof(short) == 2
typedef unsigned long              ulong;    ///< sizeof(ulong) == sizeof(long) == 4
#ifdef WIN32
typedef __int64                    int64;    ///< sizeof(int64) == sizeof(uint64) == 8
typedef unsigned __int64           uint64;
#elif defined(__GNUC__)
typedef unsigned long long         int64;
typedef long long                  uint64;
#elif defined(__TCS__)
typedef signed   long long int     int64;
typedef unsigned long long int     uint64;
#endif

#endif// __DH_TYPES_H__
#endif

#ifndef FILE_INFO_DEFINED
/// \struct FileInfo
/// \brief 
typedef struct _FileInfo
{
    char    name[108];        ///< ()
    unsigned int    attrib;            ///< 
    uint64    time;            ///< 
    uint64    size;            ///< 
}FileInfo;
#define FILE_INFO_DEFINED
#endif

struct FSOperations;

/// \class CFile
/// \brief 
class CFile
{
public:

    /// 
    enum OpenFlags {
        modeRead =         (int) 0x00000, ///< Open
        modeWrite =        (int) 0x00001, ///< 
        modeReadWrite =    (int) 0x00002, ///< Open
        shareCompat =      (int) 0x00000,
        shareExclusive =   (int) 0x00010,
        shareDenyWrite =   (int) 0x00020,
        shareDenyRead =    (int) 0x00030,
        shareDenyNone =    (int) 0x00040,
        modeNoInherit =    (int) 0x00080,
        modeCreate =       (int) 0x01000, ///< modeReadWrite
        modeNoTruncate =   (int) 0x02000, ///< modeCreate
        typeText =         (int) 0x04000, // typeText and typeBinary are
        typeBinary =       (int) 0x08000, // used in derived classes only
        osNoBuffer =       (int) 0x10000, ///< 
        osWriteThrough =   (int) 0x20000,
        osRandomAccess =   (int) 0x40000,
        osSequentialScan = (int) 0x80000,
    };

    /// 
    enum Attribute {
        normal =    0x00,
        readOnly =  0x01,
        hidden =    0x02,
        system =    0x04,
        volume =    0x08,
        directory = 0x10,
        archive =   0x20
    };

    /// 
    enum SeekPosition
    {
        begin = 0x0,
        current = 0x1,
        end = 0x2 
    };

    /// 
    CFile();

    /// 
    virtual ~CFile();

    /// 0modeAppend
    /// \param [in] pFileName 
    /// \param [in] dwFlags modeReadWrite
    /// \retval true  
    /// \retval false  
    virtual bool Open(const char* pFileName, unsigned int dwFlags = modeReadWrite);

    /// 
    virtual void Close();

    /// 
    /// UnLoad
    /// \param [in] pFileName 
    /// \retval NULL  
    /// \retval !NULL  
    unsigned char * Load(const char* pFileName);

    /// 
    void UnLoad();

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
    virtual int Puts(char *s);

    /// 
    virtual bool IsOpened();

    /// 
    /// \param oldName 
    /// \param oldName 
    static bool Rename(const char* oldName, const char* newName);

    /// 
    /// \param fileName 
    static bool Remove(const char* fileName);

    /// 
    /// \param 
    static bool MakeDirectory(const char* dirName);

    /// 
    /// \param 
    static bool RemoveDirectory(const char* dirName);

    /// 
    /// \param path 
    /// \param userFreeBytes 
    /// \param totalBytes 
    /// \param totalFreeBytes 
    ///        userFreeBytestotalFreeBytes
    static bool StatFS(const char* path,
        uint64* userFreeBytes,
        uint64* totalBytes,
        uint64* totalFreeBytes);
    
    /// 
    /// \param path 
    /// \param mode \see AccessMode
    /// \return mode
    static bool Access(const char* path, int mode);

    /// 
    /// \param path 
    /// \param info \see FileInfo
    /// \return 
    static bool Stat(const char* path, FileInfo* info);

protected:
    FILE *m_pFile;                ///< 
    unsigned char *m_pBuffer;    ///< LoadUnLoad
    unsigned int m_dwLength;    ///< 
    FSOperations* m_opt;        ///< 
};


/// \brief '*','?'
class CFileFind
{
public:
    CFileFind();
    virtual ~CFileFind();
    virtual bool findFile(const char* fileName);
    virtual bool findNextFile();
    virtual void close();
    unsigned int getLength();
    std::string getFileName();
    std::string getFilePath();
    bool isReadOnly();
    bool isDirectory();
    bool isHidden();
    bool isNormal();

protected:
    long m_handle;
    FileInfo m_fileInfo;
    FSOperations* m_opt;        ///< 
    std::string m_path;            ///< 
};

/// 
struct FSOperations
{
    FILE* (*fopen)(const char *, const char *);
    int (*fclose)(FILE *);
    size_t (*fread)(void *, size_t, size_t, FILE *);
    size_t (*fwrite)(const void *, size_t, size_t, FILE *);
    int (*fflush)(FILE *);
    int (*fseek)(FILE *, long, int);
    long (*ftell)(FILE *);
    char * (*fgets)(char *, int, FILE *);
    int (*fputs)(const char *, FILE *);
    int (*rename)(const char *oldname, const char *newname);
    int (*remove)(const char *path);
    long (*findfirst)(const char *, FileInfo *);
    int (*findnext)(long, FileInfo * );
    int (*findclose)(long);
    int (*mkdir)( const char *dirname);
    int (*rmdir)( const char *dirname);
    int (*statfs)( const char *path, uint64* userFreeBytes, uint64* totalBytes, uint64* totalFreeBytes);
    int (*access)( const char *path, int mode);
    int (*stat)( const char *path, FileInfo *);
};

/// 
/// \param path 
/// \param opts 0
void hookFS(const char* path, const FSOperations* opts);

#endif //__FILE_H__

