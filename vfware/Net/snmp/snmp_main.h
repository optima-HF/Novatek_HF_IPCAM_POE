/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: snmp_main.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _SNMP_MAIN_H_
#define _SNMP_MAIN_H_

#include "Configs/ConfigNet.h"
#include "core/snmp_config.h"

typedef enum snmp_web_type {
    SNMP_WEB_TYPE_V1 = 0,
    SNMP_WEB_TYPE_V2C = 1,
    SNMP_WEB_TYPE_V3 = 2
} snmp_web_type_t;

typedef enum snmp_web_security_level {
    SNMP_WEB_SECURITY_LEVEL_NOAUTHNOPRIV = 0,
    SNMP_WEB_SECURITY_LEVEL_AUTHNOPRIV = 1,
    SNMP_WEB_SECURITY_LEVEL_AUTHPRIV = 2
} snmp_web_security_level_t;

/// @brief SNMP
/// @param src 
/// @param dst SNMP
/// @return 0-1
int snmp_fill_agent_config(const CONFIG_NET_SNMP *src, snmp_agent_config_t *dst);

/// @brief SNMP
int snmp_web_type_count(void);

/// @brief AuthenMode
int snmp_web_auth_mode_count(void);

/// @brief SNMP
int snmp_web_type_supported(int index);

/// @brief SNMP
const char *snmp_web_type_name(int index);

/// @brief SNMP
int snmp_web_type_to_config(int index, uint *cfg_type);

/// @brief SNMP
int snmp_config_type_to_web(uint cfg_type, int *index);

/// @brief SNMP
int snmp_cfg_type_to_agent_version(uint cfg_type, snmp_agent_version_t *version);

/// @brief SecurityLevel
int snmp_web_security_level_count(void);

/// @brief SecurityLevel
const char *snmp_web_security_level_name(int index);

/// @brief SecurityLevel
int snmp_web_security_level_supported(int index);

/// @brief SecurityLevel
int snmp_web_security_level_to_config(int index, uint *cfg_level);

/// @brief SecurityLevel
int snmp_config_security_level_to_web(uint cfg_level, int *index);

/// @brief AuthenMode
const char *snmp_web_auth_mode_name(int index);

/// @brief AuthenMode
int snmp_web_auth_mode_supported(int index);

/// @brief EncryptMode
int snmp_web_priv_mode_count(void);

/// @brief EncryptMode
const char *snmp_web_priv_mode_name(int index);

/// @brief EncryptMode
int snmp_web_priv_mode_supported(int index);

/// @brief SNMP
/// @return 0-1
int snmp_start(void);

/// @brief SNMP
/// @param src 
/// @return 0-1
int snmp_update_from_web(const CONFIG_NET_SNMP *src);

/// @brief SNMP
/// @return 
void snmp_stop(void);

/// @brief SNMP
/// @return 
void snmp_on_network_change(void);

#endif  // _SNMP_MAIN_H_
