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
