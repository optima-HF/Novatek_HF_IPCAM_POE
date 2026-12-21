/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: snmp_config.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _SNMP_CONFIG_H_
#define _SNMP_CONFIG_H_

#include "snmp_agent.h"

#define SNMP_AGENT_APP_NAME "ipcam"
#define SNMP_AGENT_CONF_PATH "/var/conf"
#define SNMP_AGENT_LOG_PATH "/var/log/snmp.log"
#define SNMP_AGENT_PERSISTENT_DIR "/mnt/mtd/net-snmp"

// 
#ifndef SNMP_AGENT_SYS_DESCR
#define SNMP_AGENT_SYS_DESCR "HIFOCUS IP Camera"
#endif
#ifndef SNMP_AGENT_SYS_OBJECT_ID
#define SNMP_AGENT_SYS_OBJECT_ID ".1.3.6.1.4.1.99999.10"
#endif
#ifndef SNMP_AGENT_SYS_CONTACT
#define SNMP_AGENT_SYS_CONTACT "HIFOCUS"
#endif
#ifndef SNMP_AGENT_SYS_NAME
#define SNMP_AGENT_SYS_NAME "HIFOCUS"
#endif
#ifndef SNMP_AGENT_SYS_LOCATION
#define SNMP_AGENT_SYS_LOCATION "Unknown"
#endif
#ifndef SNMP_AGENT_SYS_SERVICES
#define SNMP_AGENT_SYS_SERVICES 72
#endif

#define SNMP_V3_USERNAME_MIN_LEN 1
#define SNMP_V3_USERNAME_MAX_LEN 32
#define SNMP_V3_PASSPHRASE_MIN_LEN 8
#define SNMP_AGENT_TEXT_LEN 64
#ifndef SNMP_AGENT_LEGACY_PERSISTENT_CLEANUP
#define SNMP_AGENT_LEGACY_PERSISTENT_CLEANUP 0
#endif

// NET-SNMP,
#ifndef NET_SNMP_INTERNAL_DEBUG_ENABLE
#define NET_SNMP_INTERNAL_DEBUG_ENABLE 0
#endif

#if NET_SNMP_INTERNAL_DEBUG_ENABLE
#define NET_SNMP_DEGUG_REGISTER_TOKENS_STR "snmp_agent,transport,usm,snmpv3"
#else
#define NET_SNMP_DEGUG_REGISTER_TOKENS_STR ""
#endif

// ,
#define SNMP_LOG_OUTPUT_FILE 1
#define SNMP_LOG_OUTPUT_STDERR 2
#ifndef SNMP_AGENT_LOG_OUTPUT
#define SNMP_AGENT_LOG_OUTPUT SNMP_LOG_OUTPUT_FILE
#endif

// 
#ifndef SNMP_AGENT_LOG_LEVEL
#define SNMP_AGENT_LOG_LEVEL LOG_DEBUG
#endif

// 
#ifndef SNMP_AGENT_LOG_TIMESTAMP
#define SNMP_AGENT_LOG_TIMESTAMP 1
#endif

// ,(SNMP_LOG_OUTPUT_FILE)
#ifndef SNMP_AGENT_LOG_AUTO_CLEAR
#define SNMP_AGENT_LOG_AUTO_CLEAR 1
#endif
#ifndef SNMP_AGENT_LOG_AUTO_CLEAR_MINUTES
#define SNMP_AGENT_LOG_AUTO_CLEAR_MINUTES (6 * 60)
#endif

/// @brief SNMP
/// @param cfg 
/// @return 0-1
int snmp_config_set_defaults(snmp_agent_config_t *cfg);

/// @brief SNMP
/// @param cfg 
/// @return 0-1
int snmp_config_validate(const snmp_agent_config_t *cfg);

/// @brief net-snmp
/// @param cfg SNMP
/// @return 0-1
int snmp_config_write_file(const snmp_agent_config_t *cfg);

/// @brief SNMPnet-snmp
/// @param cfg SNMP
/// @return 0-1
int snmp_config_apply_runtime(const snmp_agent_config_t *cfg);

/// @brief net-snmp
/// @param log_path 
/// @param enable_debug debug token
void snmp_config_prepare_log(const char *log_path, int enable_debug);

/// @brief 
/// @param log_path 
/// @return 0-1
int snmp_config_reopen_file_log(const char *log_path);

/// @brief SNMPnet-snmp
/// @param priority syslog
/// @param fmt printf
void snmp_diag_log(int priority, const char *fmt, ...);

#endif  // _SNMP_CONFIG_H_
