/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: bleCtr.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef _BLECTR_H_
#define _BLECTR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    /** The type of the address. */
    unsigned char  type;

    /** The value of the address as an array of 6 bytes. */
    unsigned char  val[6];
} bleCtr_addr_t;


struct ble_Ctl_param {
    /** Advertising PDU type. Can be one of following constants:
     *  - BLE_HCI_ADV_RPT_EVTYPE_ADV_IND
     *  - BLE_HCI_ADV_RPT_EVTYPE_DIR_IND
     *  - BLE_HCI_ADV_RPT_EVTYPE_SCAN_IND
     *  - BLE_HCI_ADV_RPT_EVTYPE_NONCONN_IND
     *  - BLE_HCI_ADV_RPT_EVTYPE_SCAN_RSP
     */
    unsigned char event_type;

    /** Advertising Data length */
    unsigned char length_data;

    /** Advertiser address */
    bleCtr_addr_t addr;

    /** Received signal strength indication in dBm (127 if unavailable) */
    unsigned char rssi;

    /** Advertising data */
    const unsigned char *data;

    /** Directed advertising address.  Valid for BLE_HCI_ADV_RPT_EVTYPE_DIR_IND
     * event type (BLE_ADDR_ANY otherwise).
     */
    bleCtr_addr_t direct_addr;
};


typedef int ble_scanCb_fn(struct ble_Ctl_param* param);

int init_ble(char * advName,int advlen);
int startAdv();
int stopAdv();
int set_scanCb(ble_scanCb_fn* func);
int startScan();
int stopScan();

#ifdef __cplusplus
}
#endif

#endif //_BLECTR_H_