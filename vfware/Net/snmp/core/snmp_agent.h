/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: snmp_agent.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _SNMP_AGENT_H_
#define _SNMP_AGENT_H_

typedef enum snmp_agent_version {
    SNMP_AGENT_VERSION_V1 = 1,
    SNMP_AGENT_VERSION_V2C = 2,
    SNMP_AGENT_VERSION_V3 = 3
} snmp_agent_version_t;

typedef enum snmp_agent_auth_mode {
    SNMP_AGENT_AUTH_NONE = 0,
    SNMP_AGENT_AUTH_MD5,
    SNMP_AGENT_AUTH_SHA,
    SNMP_AGENT_AUTH_SHA224,
    SNMP_AGENT_AUTH_SHA256,
    SNMP_AGENT_AUTH_SHA384,
    SNMP_AGENT_AUTH_SHA512
} snmp_agent_auth_mode_t;

typedef enum snmp_agent_priv_mode {
    SNMP_AGENT_PRIV_NONE = 0,
    SNMP_AGENT_PRIV_DES,
    SNMP_AGENT_PRIV_AES,
    SNMP_AGENT_PRIV_AES192,
    SNMP_AGENT_PRIV_AES256
} snmp_agent_priv_mode_t;

// Trap
typedef struct snmp_agent_trap_config {
    int enabled;              // Trap
    const char *community;    // Trap
    const char *server_addr;  // Trap
    unsigned short port;      // Trap
} snmp_agent_trap_config_t;

// 
typedef struct snmp_agent_access_config {
    const char *ro_community; // community
    const char *rw_community; // community
    const char *username;     // v3
    snmp_agent_auth_mode_t auth_mode;
    const char *auth_password;
    snmp_agent_priv_mode_t priv_mode;
    const char *priv_password;
} snmp_agent_access_config_t;

// SNMP
typedef struct snmp_agent_config {
    int enabled;                       // SNMP
    snmp_agent_version_t version;     // SNMP
    const char *listen_ports;         // 
    unsigned short agent_port;        // 
    int enable_debug;                 // 
    int read_configs;                 // 
    snmp_agent_access_config_t access;
    snmp_agent_trap_config_t trap;
} snmp_agent_config_t;

/// @brief SNMP
/// @param cfg NULL
/// @return 0-1
int snmp_agent_start(const snmp_agent_config_t *cfg);

/// @brief SNMP
/// @param cfg 
/// @return 0-1
int snmp_agent_update_config(const snmp_agent_config_t *cfg);

/// @brief SNMP
/// @return 
void snmp_agent_stop(void);

/// @brief SNMP
/// @return 
void snmp_agent_request_restart(void);

/// @brief SNMP
/// @return 
void snmp_agent_wakeup(void);

#endif  // _SNMP_AGENT_H_
