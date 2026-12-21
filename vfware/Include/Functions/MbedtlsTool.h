/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: MbedtlsTool.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef METLS_H
#define METLS_H
#if 0 //defined(EDMPCLOUD) || defined(TUTK)
#include "System/Object.h"
#include "mbedtls/rsa.h"
#include "mbedtls/pem.h"
#include "mbedtls/x509.h"
#include "mbedtls/x509_crt.h"
#include "mbedtls/x509_csr.h"
#include "mbedtls/error.h"
#include "mbedtls/platform.h"
#include "mbedtls/pk.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ssl.h"
#include "mbedtls/aes.h"



typedef struct
{
	char key[32]; //AES-256
	char iv[16];
} T_AESINFO;

class CMbedtlsTool
{
public:
	PATTERN_SINGLETON_DECLARE(CMbedtlsTool);
	CMbedtlsTool();
	~CMbedtlsTool();

    // generate keys and cert
    void generate_keys_and_cert_v2(const char *ca_cert_file, const char *ser_cert_file, const char *private_key_file, const char *public_key_file);
    
    int aes_encrypt_decrypt_file(char* filepath, int mode); // mode: 1:encrypt 2:decrypt

private:
    void generate_rsa_key_pair(mbedtls_pk_context *key, mbedtls_entropy_context *entropy, mbedtls_ctr_drbg_context *ctr_drbg);
    void generate_ca_certificate(mbedtls_x509write_cert *cert_ctx, mbedtls_pk_context *key, mbedtls_entropy_context *entropy, mbedtls_ctr_drbg_context *ctr_drbg);
    void generate_server_certificate(mbedtls_x509write_cert *cert_ctx, mbedtls_pk_context *server_key, mbedtls_pk_context *ca_key, 
                                mbedtls_entropy_context *entropy, mbedtls_ctr_drbg_context *ctr_drbg);
    void save_private_key_to_file(mbedtls_pk_context *key, const int keytype /*0:private 1:public*/,const char *filename);
    void save_certificate_to_file(mbedtls_x509write_cert *cert_ctx, const char *filename, mbedtls_ctr_drbg_context *ctr_drbg);

    int encrypt_data_by_aes_cbc(unsigned char *input,int input_length,unsigned char *encrypted_data);
    int decrypt_data_by_aes_cbc(unsigned char *encrypted_data,int encrypted_length,unsigned char *decrypted_data);

private:
    T_AESINFO m_aes;


};

#define g_MbedtlsTool (*CMbedtlsTool::instance())
#endif
#endif /* METLS_H */