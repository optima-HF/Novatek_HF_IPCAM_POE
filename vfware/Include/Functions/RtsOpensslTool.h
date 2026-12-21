/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: RtsOpensslTool.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef OPENSSL_TOOL_H
#define OPENSSL_TOOL_H

#ifdef USEOPENSSL
#define USE_OPENSSL 1 
#endif 

#ifdef USEMBDETLS
#define USE_MEDTLS 1  
#endif 


/*  */
typedef struct CertInfo {
    // 
    std::string country;           //  (C)
    std::string state;             // / (ST)
    std::string city;              //  (L)
    std::string organization;      //  (O)
    std::string organizationalUnit; //  (OU)
    std::string commonName;        //  (IP)
    std::string email;             // 
    int validDays;                 // 
    std::string startDate;         // 2020-08-02 00:00:00
    std::string endDate;           // 2021-08-01 23:59:59
    int keySize;                   // RSA
    bool isCA;                     // CA
    int pathLength;                // CACACA,-1

    // Subject
    std::string subjectDN;         // Subject DN
    
    // Issuer
    std::string issuerDN;          // Issuer DN
    std::string issuerCountry;     // 
    std::string issuerState;       // 
    std::string issuerCity;        // 
    std::string issuerOrganization; // 
    std::string issuerOrganizationalUnit; // 
    std::string issuerCommonName;  // 
    std::string issuerEmail;       // 
}CertInfo_t;

bool RtsGetCustomCertInfo(CertInfo& caInfo, CertInfo& serverInfo);

#if USE_OPENSSL

#include "System/Object.h"
#include "openssl/conf.h"
#include "openssl/evp.h"
#include "openssl/err.h"
#include "openssl/engine.h"
#include <openssl/provider.h> 
#include "openssl/x509.h"
#include "openssl/x509v3.h"
#include "openssl/pem.h"
#include "openssl/rsa.h"
#include "openssl/bio.h"
#include "openssl/ec.h"

class CRtsOpensslTool
{
public:
	PATTERN_SINGLETON_DECLARE(CRtsOpensslTool);
	CRtsOpensslTool();
	~CRtsOpensslTool();

    /*  */
    int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *ciphertext);
    int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *plaintext); 
    int aes_encrypt_decrypt_file(char* filepath, int mode);

    /*  */
    // 
    bool generateSelfSignedCertificate(const CertInfo& info, const std::string& certFile,const std::string& keyFile);
    bool generateSelfSignedCertificateV2(const CertInfo& caInfo,
                                         const CertInfo& serverInfo,
                                         const std::string& caCertFile,
                                         const std::string& caKeyFile,
                                         const std::string& certFile,
                                         const std::string& keyFile);
    // 
    bool generateSelfSignedCertificateByFile(const std::string& caCertFile,const std::string& caKeyFile,const std::string& certFile,const std::string& keyFile);
                                         
    // CA
    bool generateCACertificate(const CertInfo& info,const std::string& certFile,const std::string& keyFile);
    // (CSR)
    bool generateCSR(const CertInfo& info,const std::string& csrFile,const std::string& keyFile);
    // CACSR
    bool signCSR(const std::string& csrFile,const std::string& caCertFile,const std::string& caKeyFile,const std::string& outputCertFile,int validDays = 365);
    // 
    bool verifyCertificate(const std::string& certFile,const std::string& caCertFile = "");
    // 
    std::string getCertificateInfo(const std::string& certFile);
    // 
    CertInfo getCertificateSummary(const std::string& certFile);
    // 
    bool isCertificateExpired(const std::string& certFile);
    // 
    static std::pair<std::string, std::string> getCertificateValidity(const std::string& certFile);
    // 
    static std::string getCertificateSerialNumber(const std::string& certFile);
    // 
    static bool checkCertificateUsage(const std::string& certFile, const std::string& usage);
    // 
    bool saveCertificateContent(const std::string& certContent, const std::string& filename);
    // 
    bool saveKeyContent(const std::string& keyContent, const std::string& filename);
    // 
    std::string getCertificateContent(const std::string& filename);
    // 
    std::string getKeyContent(const std::string& filename);

private:
    /*  */
    // RSA
    EVP_PKEY* generateRSAKey(int keySize);
    // 
    bool setSubjectName(X509_NAME* name, const CertInfo& info);
    // 
    bool addExtensions(X509* cert, X509* issuer, const std::string& usage, bool isCA = false, int pathLength = -1);
    // 
    bool savePrivateKey(EVP_PKEY* key, const std::string& filename);
    // 
    bool saveCertificate(X509* cert, const std::string& filename);
    // 
    X509* loadCertificate(const std::string& filename);
    // 
    EVP_PKEY* loadPrivateKey(const std::string& filename);
    static std::string formatTime(const ASN1_TIME* time);
    static void printOpenSSLErrors();
    // 
    std::string formatASN1TimeString(const std::string& asn1TimeStr);

};


#define g_RtsOpensslTool (*CRtsOpensslTool::instance())

#endif // USE_OPENSSL


#if USE_MEDTLS
#include "System/Object.h"
#include "mbedtls/mbedtls_config.h"
#include "mbedtls/x509.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/x509_csr.h"
#include "mbedtls/pk.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/error.h"
#include "mbedtls/base64.h"

class CRtsMbedtlsTool
{
public:
    PATTERN_SINGLETON_DECLARE(CRtsMbedtlsTool);
    CRtsMbedtlsTool();
    ~CRtsMbedtlsTool();

    int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *ciphertext);
    int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *plaintext);
    int aes_encrypt_decrypt_file(char* filepath, int mode);

    bool generateSelfSignedCertificate(const CertInfo& info, const std::string& certFile, const std::string& keyFile);
    bool generateSelfSignedCertificateV2(const CertInfo& caInfo,
                                            const CertInfo& serverInfo,
                                            const std::string& caCertFile,
                                            const std::string& caKeyFile,
                                            const std::string& certFile,
                                            const std::string& keyFile);
    bool generateSelfSignedCertificateByFile(const std::string& caCertFile,const std::string& caKeyFile,const std::string& certFile,const std::string& keyFile);
    bool generateCACertificate(const CertInfo& info, const std::string& certFile, const std::string& keyFile);
    bool generateCSR(const CertInfo& info, const std::string& csrFile, const std::string& keyFile);
    bool signCSR(const std::string& csrFile, const std::string& caCertFile, const std::string& caKeyFile, const std::string& outputCertFile, int validDays = 365);
    bool verifyCertificate(const std::string& certFile, const std::string& caCertFile = "");
    std::string getCertificateInfo(const std::string& certFile);
    CertInfo getCertificateSummary(const std::string& certFile);
    bool isCertificateExpired(const std::string& certFile);
    static std::pair<std::string, std::string> getCertificateValidity(const std::string& certFile);
    static std::string getCertificateSerialNumber(const std::string& certFile);
    static bool checkCertificateUsage(const std::string& certFile, const std::string& usage);
    bool saveCertificateContent(const std::string& certContent, const std::string& filename);
    bool saveKeyContent(const std::string& keyContent, const std::string& filename);
    std::string getCertificateContent(const std::string& filename);
    std::string getKeyContent(const std::string& filename);

private:
    mbedtls_pk_context generateRSAKey(int keySize);
    std::string buildSubjectName(const CertInfo& info);
    bool addExtensions(mbedtls_x509write_cert* cert, const CertInfo& info);
    bool savePrivateKey(mbedtls_pk_context* key, const std::string& filename);
    bool saveCertificate(mbedtls_x509write_cert* cert, const std::string& filename,int (*f_rng)(void *, unsigned char *, size_t),void *p_rng);
    mbedtls_x509_crt*  loadCertificate(const std::string& filename);
    mbedtls_pk_context* loadPrivateKey(const std::string& filename);
    static std::string formatTime(const mbedtls_x509_time* time);
    static void printMbedtlsErrors(int error_code);
    std::string formatASN1TimeString(const std::string& asn1TimeStr);

    mbedtls_entropy_context m_entropy;
    mbedtls_ctr_drbg_context m_ctr_drbg;
};


#define g_RtsOpensslTool (*CRtsMbedtlsTool::instance())

#endif //USE_MEDTLS 

#ifdef STQC_CRYPTO
#include "System/Object.h"
#include "openssl/conf.h"
#include "openssl/evp.h"
#include "openssl/err.h"
#include "openssl/engine.h"
#include "openssl/x509.h"
#include "openssl/x509v3.h"
#include "openssl/pem.h"
#include "openssl/rsa.h"
#include "openssl/bio.h"
#include "openssl/ec.h"
#include "openssl/crypto.h"
/*  */ 
class CRtsCryptoTool
{
public:
    PATTERN_SINGLETON_DECLARE(CRtsCryptoTool);
    CRtsCryptoTool();
    ~CRtsCryptoTool();

    int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *ciphertext);
    int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *plaintext);
    int aes_encrypt_decrypt_file(char* filepath, int mode);
    int encrypt_video_frame(bool loop, unsigned char* buf, unsigned int size);
    int decrypt_video_frame(bool loop, unsigned char* buf, unsigned int size);

    /*! Account password field: AES-256-GCM + Base64, with "GCM:" prefix.
     *  Blob is 12-byte IV + ciphertext + 16-byte tag. If GCM fails, falls back to AES-256-CBC with "AES:".
     *  Video/file stay on encrypt()/decrypt() CBC.
     *  \return length of out (excluding NUL) on success, <0 on failure
     */
    int encrypt_password_to_aes_b64(const char* plain, char* out, int outCap);
    /*! Decrypt password stored as "GCM:" + Base64, or legacy "AES:" + Base64 (AES-256-CBC).
     *  \return length of plaintext on success, <0 on failure
     */
    int decrypt_password_from_aes_b64(const char* in, char* out, int outCap);
};

#define g_RtsCryptoTool (*CRtsCryptoTool::instance())

#endif
#endif /* OPENSSL_TOOL_H */