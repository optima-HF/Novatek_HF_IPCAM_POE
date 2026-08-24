/*
 * Standalone RSA-SHA256 signature verification (device-side).
 * Extracted from vfware/Functions/Upgrader.cpp (OpenSSL build path).
 *
 * Public key path on device: /mnt/custom/verity_key0.pem
 * Sample public key in release: keys/upgrade_verify_pubkey.pem
 *
 * Build example:
 * gcc -DUSE_OPENSSL verify_sign.c -lssl -lcrypto -o verify_sign_demo
 */

#include <stdio.h>
#include <string.h>

#ifndef PUBLIC_KEY_FILE
#define PUBLIC_KEY_FILE "/mnt/custom/verity_key0.pem"
#endif

#ifdef USE_OPENSSL

#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>

static int get_hash_from_data_sha256(const unsigned char *dataBuffer, int dataLen,
 unsigned char *hash)
{
 EVP_MD_CTX *mdctx;

 if (!dataBuffer || !hash || dataLen < 0) {
 return -1;
 }

 mdctx = EVP_MD_CTX_new();
 if (!mdctx) {
 return -1;
 }

 if (EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1) {
 EVP_MD_CTX_free(mdctx);
 return -1;
 }

 if (EVP_DigestUpdate(mdctx, dataBuffer, (size_t)dataLen) != 1) {
 EVP_MD_CTX_free(mdctx);
 return -1;
 }

 {
 unsigned int digest_len = 0;
 if (EVP_DigestFinal_ex(mdctx, hash, &digest_len) != 1) {
 EVP_MD_CTX_free(mdctx);
 return -1;
 }
 EVP_MD_CTX_free(mdctx);
 if (digest_len != SHA256_DIGEST_LENGTH) {
 return -1;
 }
 }

 return 0;
}

int verify_sign(unsigned char *hashData, int hashLen,
 unsigned char *signData, int signDataLen)
{
 int ret = -1;
 EVP_PKEY *pkey = NULL;
 FILE *fp = NULL;
 EVP_PKEY_CTX *pctx = NULL;
 int verify_ret = 0;
 unsigned char hash_buffer[SHA256_DIGEST_LENGTH];

 if (!hashData || hashLen <= 0 || !signData || signDataLen <= 0) {
 return -1;
 }

 fp = fopen(PUBLIC_KEY_FILE, "r");
 if (!fp) {
 printf("Failed to open public key file: %s\n", PUBLIC_KEY_FILE);
 return -1;
 }

 pkey = PEM_read_PUBKEY(fp, NULL, NULL, NULL);
 fclose(fp);
 if (!pkey) {
 printf("Failed to read public key.\n");
 return -1;
 }

 if (get_hash_from_data_sha256(hashData, hashLen, hash_buffer) != 0) {
 printf("Failed to compute SHA256 hash.\n");
 EVP_PKEY_free(pkey);
 return -1;
 }

 pctx = EVP_PKEY_CTX_new(pkey, NULL);
 if (!pctx) {
 goto cleanup;
 }

 if (EVP_PKEY_verify_init(pctx) <= 0) {
 goto cleanup;
 }

 if (EVP_PKEY_CTX_set_rsa_padding(pctx, RSA_PKCS1_PADDING) <= 0) {
 goto cleanup;
 }

 if (EVP_PKEY_CTX_set_signature_md(pctx, EVP_sha256()) <= 0) {
 goto cleanup;
 }

 verify_ret = EVP_PKEY_verify(pctx, signData, (size_t)signDataLen,
 hash_buffer, SHA256_DIGEST_LENGTH);
 ret = (verify_ret == 1) ? 0 : -1;

cleanup:
 if (pctx) {
 EVP_PKEY_CTX_free(pctx);
 }
 if (pkey) {
 EVP_PKEY_free(pkey);
 }

 return ret;
}

#else

int verify_sign(unsigned char *hashData, int hashLen,
 unsigned char *signData, int signDataLen)
{
 (void)hashData;
 (void)hashLen;
 (void)signData;
 (void)signDataLen;
 printf("Build with -DUSE_OPENSSL\n");
 return -1;
}

#endif
