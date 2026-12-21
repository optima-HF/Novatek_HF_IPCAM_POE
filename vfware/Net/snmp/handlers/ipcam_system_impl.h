/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ipcam_system_impl.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _IPCAM_SYSTEM_IMPL_H_
#define _IPCAM_SYSTEM_IMPL_H_

#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
#include <net-snmp/agent/net-snmp-agent-includes.h>

/// @brief ipcamCpuUsage
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamCpuUsage(netsnmp_variable_list *var);

/// @brief ipcamMemoryUsage
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamMemoryUsage(netsnmp_variable_list *var);

/// @brief ipcamMemoryTotalKB
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamMemoryTotalKB(netsnmp_variable_list *var);

/// @brief ipcamMemoryUsedKB
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamMemoryUsedKB(netsnmp_variable_list *var);

/// @brief ipcamAlarmEventCode
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmEventCode(netsnmp_variable_list *var);

/// @brief ipcamAlarmEventName
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmEventName(netsnmp_variable_list *var);

/// @brief ipcamAlarmIndex
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmIndex(netsnmp_variable_list *var);

/// @brief ipcamAlarmAction
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmAction(netsnmp_variable_list *var);

/// @brief ipcamAlarmTimestamp
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmTimestamp(netsnmp_variable_list *var);

/// @brief ipcamAlarmMessage
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamAlarmMessage(netsnmp_variable_list *var);



/// @brief ipcamSystemAlarmNotification Trap
/// @return SNMP
int ipcam_system_send_ipcamSystemAlarmNotification(void);

/// @brief ipcamSystemAlarmNotification Inform
/// @return SNMP
int ipcam_system_inform_ipcamSystemAlarmNotification(void);

/// @brief 
void ipcam_system_start_alarm_notifier(void);

/// @brief 
void ipcam_system_stop_alarm_notifier(void);

/// @brief CPU
void ipcam_system_start_cpu_sampler(void);

/// @brief CPU
void ipcam_system_stop_cpu_sampler(void);

/// @brief SNMP
void ipcam_system_process_async_notifications(void);

/// @brief ipcamFirmwareVersion
/// @param var 
/// @return SNMP
int ipcam_system_get_ipcamFirmwareVersion(netsnmp_variable_list *var);

#endif  // _IPCAM_SYSTEM_IMPL_H_
