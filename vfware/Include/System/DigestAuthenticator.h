/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: DigestAuthenticator.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _DIGEST_AUTHENTICATOR_H_
#define _DIGEST_AUTHENTICATOR_H_

#include <string>

// A class used for digest authentication.
// The "realm", and "nonce" fields are supplied by the server
// (in a "401 Unauthorized" response).
// The "username" and "password" fields are supplied by the client.
class CAuthenticator
{
public:
	CAuthenticator();
	CAuthenticator(const char* username, const char* password, bool passwordIsMD5 = false);
	// If "passwordIsMD5" is True, then "password" is actually the value computed
	// by md5(<username>:<realm>:<actual-password>)
	CAuthenticator(const CAuthenticator& orig);
	CAuthenticator& operator=(const CAuthenticator& rightSide);
	virtual ~CAuthenticator();

	void reset();
	void setRealmAndNonce(const char* realm, const char* nonce);
	void setRealmAndRandomNonce(char const* realm);
	// as above, except that the nonce is created randomly.
	// (This is used by servers.)
	void setUsernameAndPassword(const char* username, const char* password, bool passwordIsMD5 = false);
	// If "passwordIsMD5" is True, then "password" is actually the value computed
	// by md5(<username>:<realm>:<actual-password>)

	const char* realm() const { return m_Realm.c_str(); }
	const char* nonce() const { return m_Nonce.c_str(); }
	const char* username() const { return m_Username.c_str(); }
	const char* password() const { return m_Password.c_str(); }

	std::string computeDigestResponse(const char* cmd, const char* url);
	int generateMd5(const unsigned char *pSrc, unsigned int iSrcLen, char *pDst);

private:
	void resetRealmAndNonce();
	void resetUsernameAndPassword();
	void assignRealmAndNonce(const char* realm, const char* nonce);
	void assignUsernameAndPassword(const char* username, const char* password, bool passwordIsMD5);
	void assign(const char* realm, const char* nonce,
		const char* username, const char* password, bool passwordIsMD5);
	// 16
	unsigned char Number2Char(unsigned char input);

private:
	std::string m_Realm;
	std::string m_Nonce;
	std::string m_Username;
	std::string m_Password;
	bool m_PasswordIsMD5;
};


#endif
