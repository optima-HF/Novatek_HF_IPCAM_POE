/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
/*
 * des.h - _explain_
 *
 * Copyright (C) 2007 dahua Technologies, All Rights Reserved.
 *
 * $Id: des.h 2023 2007-5-24 15:00:09Z wujj $
 *
 *  Explain:
 *     -explain-
 *
 *  Update:
 *     2007-5-24 15:00:09 WuJunjie 10221 Create
 */
/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
#ifndef _DES_H
#define _DES_H

#ifdef __cplusplus
extern "C"
{
#endif

	/*! 
	  * \param  pResult  
			 >= ((iOrigLen+7)/8)*8 
			iOrigLen8
			pResultpOrig
	  * \param  pOrig 
	  * \param  iOrigLen 
	  * \param  pKey  1616
	  * \param  iKeylen 
	  * \return : <0(Byte)
	  */
	int DesEncrypt(char *pResult,
	               char *pOrig,
	               long iOrigLen,
	               const char *pKey,
	               int iKeylen);

	/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/

	/*! 
	  * \param  pResult 
	  * \param  pOrig 
	  * \param  iOrigLen 
	  * \param  pKey 
	  * \param  iKeylen 
	  * \return : <0
	  */
	int DesDecrypt(char *pResult,
	               char *pOrig,
	               long iOrigLen,
	               const char *pKey,
	               int iKeylen);

	/*-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-*/
	/*! 
	  * \param  pResult  
			 >= ((iOrigLen+7)/8)*8 
			iOrigLen8
			pResultpOrig
	  * \param  pOrig 
	  * \param  iOrigLen 
	  * \param  pKey  88
	  * \param  iKeylen 
	  * \return : <0(Byte)
	  */
	int ez_des_ecb_encrypt(unsigned char *pResult,
	                    unsigned char *pOrig,
	                    long iOrigLen,
	                    const char *pKey,
	                    int iKeylen);

	int ez_des_ecb_decrypt(unsigned char *pResult,
	                    unsigned char *pOrig,
	                    long iOrigLen,
	                    const char *pKey,
	                    int iKeylen);

#ifdef __cplusplus
}
#endif

#endif //_DES_H
