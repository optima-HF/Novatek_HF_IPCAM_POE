/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: HwStressTest.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __HW_STRESS_TEST_H__
#define __HW_STRESS_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Start IRCUT 2s toggle + continuous speaker loop (no-op if HW_STRESS_TEST=0). */
void HwStressTest_Start(void);

#ifdef __cplusplus
}
#endif

#endif
