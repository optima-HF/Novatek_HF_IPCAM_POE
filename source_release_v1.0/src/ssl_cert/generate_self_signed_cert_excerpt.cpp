/* EXCERPT - see README for original path and build context */
bool CRtsOpensslTool::generateSelfSignedCertificate(const CertInfo& info,
 const std::string& certFile,
 const std::string& keyFile) 
{
 // Generate RSA key pair
 EVP_PKEY* pkey = generateRSAKey(info.keySize);
 if (!pkey) 
 {
 printf("Failed to generate RSA key\n");
 return false;
 }

 // X509
 X509* x509 = X509_new();
 if (!x509) 
 {
 printf("Failed to create X509 certificate\n");
 EVP_PKEY_free(pkey);
 return false;
 }

 // (V3)
 X509_set_version(x509, 2);

 ASN1_INTEGER_set(X509_get_serialNumber(x509), 1);

 // 2025 202512 2025-12-1
 time_t now = time(NULL);
 struct tm tm = *localtime(&now); 
 // printf("tm.tm_year:%d tm.tm_mon:%d\n",tm.tm_year,tm.tm_mon);
 if (tm.tm_year < (2025 - 1900) ||
 (tm.tm_year == (2025 - 1900) && tm.tm_mon < (12 -1) )) // 0-11
 {
 tm.tm_year = 2025 - 1900;
 tm.tm_mon = 12 - 1;
 tm.tm_mday = 1;
 }
 time_t t = mktime(&tm); 
 X509_time_adj_ex(X509_get_notBefore(x509), 0, 0, &t);
 X509_time_adj_ex(X509_get_notAfter(x509), info.validDays, 0, &t);
 // X509_gmtime_adj(X509_get_notBefore(x509), 0);
 // X509_gmtime_adj(X509_get_notAfter(x509), info.validDays * 24 * 3600);

 X509_set_pubkey(x509, pkey);

 X509_NAME* name = X509_get_subject_name(x509);
 if (!setSubjectName(name, info)) 
 {
 printf("Failed to set subject name\n");
 X509_free(x509);
 EVP_PKEY_free(pkey);
 return false;
 }

 X509_set_issuer_name(x509, name);

 std::string usage = info.isCA ? "digitalSignature,keyEncipherment,keyCertSign,cRLSign" : "digitalSignature,keyEncipherment";
 if (!addExtensions(x509, x509, usage, info.isCA, info.pathLength)) 
 {
 printf("Failed to add extensions\n");
 X509_free(x509);
 EVP_PKEY_free(pkey);
 return false;
 }

 if (!X509_sign(x509, pkey, EVP_sha256())) 
 {
 printf("Failed to sign certificate\n");
 printOpenSSLErrors();
 X509_free(x509);
 EVP_PKEY_free(pkey);
 return false;
 }

 bool success = saveCertificate(x509, certFile) && savePrivateKey(pkey, keyFile);

 X509_free(x509);
 EVP_PKEY_free(pkey);

 return success;
}

bool CRtsOpensslTool::generateSelfSignedCertificateV2(const CertInfo& caInfo,
 const CertInfo& serverInfo,
 const std::string& caCertFile,
 const std::string& caKeyFile,
 const std::string& certFile,
