/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ipcam_demo_impl.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _IPCAM_DEMO_IMPL_H_
#define _IPCAM_DEMO_IMPL_H_

#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
#include <net-snmp/agent/net-snmp-agent-includes.h>

/// @brief ipcamVersion
/// @param var 
/// @return SNMP
int ipcam_demo_get_ipcamVersion(netsnmp_variable_list *var);

/// @brief ipcamOnlineUsers
/// @param var 
/// @return SNMP
int ipcam_demo_get_ipcamOnlineUsers(netsnmp_variable_list *var);

/// @brief ipcamOnlineUsers
/// @param reqinfo 
/// @param requests 
/// @return SNMP
int ipcam_demo_set_ipcamOnlineUsers(netsnmp_agent_request_info *reqinfo, netsnmp_request_info *requests);


/// @brief ipcamOnlineUserTable
typedef struct ipcam_demo_ipcamOnlineUserTable_entry_s {
    long ipcamOnlineUserIndex;
    char ipcamOnlineUserName[256];
    size_t ipcamOnlineUserName_len;
    char ipcamOnlineUserRemoteAddr[256];
    size_t ipcamOnlineUserRemoteAddr_len;
} ipcam_demo_ipcamOnlineUserTable_entry_t;

/// @brief ipcamOnlineUserTable
/// @param table_data tdata
/// @return 0
int ipcam_demo_load_ipcamOnlineUserTable(netsnmp_tdata *table_data);

/// @brief ipcamOnlineUserTable
/// @param table_data tdata
void ipcam_demo_free_ipcamOnlineUserTable(netsnmp_tdata *table_data);


/// @brief ipcamOnlineUsersTrap Trap
/// @return SNMP
int ipcam_demo_send_ipcamOnlineUsersTrap(void);

/// @brief ipcamOnlineUsersTrap Inform
/// @return SNMP
int ipcam_demo_inform_ipcamOnlineUsersTrap(void);

#endif  // _IPCAM_DEMO_IMPL_H_
