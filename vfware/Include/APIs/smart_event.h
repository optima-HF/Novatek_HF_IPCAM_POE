/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: smart_event.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef SMART_EVENT_H
#define SMART_EVENT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>

/* ai  */
#define SMARTEV_HUMAN_MAX_NUMS 1    /*  */
#define SMARTEV_CRL_MAX_NUMS  6     /* smartev_state_t 32 */
#define SMARTEV_REG_MAX_NUMS  3     /* smartev_state_t 32 */
#define SMARTEV_RES_MAX_NUMS  32    /* 32 */
#define SMARTEV_MOTION_MAX_NUMS 1   /* smartev_state_t 32 */

/*  */
#define SMARTEV_ENABLE_SOFTWARE_OFFLOAD 1   /*  */ 

/*  */
#define SMARTEV_COLOR_RED     "\033[1;31m"
#define SMARTEV_COLOR_GREEN   "\033[1;32m"
#define SMARTEV_COLOR_YELLOW  "\033[1;33m"
#define SMARTEV_COLOR_RESET   "\033[0m"
#define SMARTEV_ERROR(fmt, ...)\
    do {\
        printf(SMARTEV_COLOR_RED "[smartev] <%s:%d> " fmt SMARTEV_COLOR_RESET, __FILE__, __LINE__, ##__VA_ARGS__);\
    } while(0)
#define SMARTEV_WARN(fmt, ...)\
    do {\
        printf(SMARTEV_COLOR_YELLOW "[smartev] <%s:%d> " fmt SMARTEV_COLOR_RESET, __FILE__, __LINE__, ##__VA_ARGS__);\
    } while(0)
#define SMARTEV_INFO(fmt, ...)\
    do {\
        printf(SMARTEV_COLOR_GREEN "[smartev] " fmt SMARTEV_COLOR_RESET, ##__VA_ARGS__);\
    } while(0)

/*  */
typedef unsigned int  smartev_coord_t;      /*  */
typedef unsigned char smartev_sens_t;       /*  */
typedef unsigned char smartev_bool_t;       /*  */
typedef unsigned char smartev_category_t;     /*  */
typedef float smartev_score_t;              /*  */
typedef unsigned long long smartev_tick_t;  /*  */
typedef unsigned short smartev_tcd_t;       /*  */
typedef unsigned long int smartev_ptr_t;    /*  */

typedef enum {
	SMARTEV_TYPE_PVDCNN = (1 << 0),
	SMARTEV_TYPE_MOTION = (1 << 1),
	SMARTEV_TYPE_FDCNN  = (1 << 2)
} smartev_type_t;

typedef enum {
    SMARTEV_CATEGORY_NONE = 0,
    SMARTEV_CATEGORY_HUMAN = (1 << 1),
    SMARTEV_CATEGORY_VEHICLE = (1 << 2),
    SMARTEV_CATEGORY_FACE = (1 << 3)
} smartev_event_mask_t;

/* web 0-8192 */
typedef struct {
    smartev_coord_t x;
    smartev_coord_t y;
} smartev_pt_t;

/*  */
typedef struct {
    smartev_category_t category;    /*  */
	smartev_score_t 	score;      /*  */
	int x1; /* x */
	int y1; /* y */
	int x2; /* x */
	int y2; /* y */
} smartev_result_t;

/*  */
typedef struct {
    smartev_tick_t timestamp;   /*  */
    unsigned int state;         /*  */
} smartev_state_t;

/*  */
typedef struct {
    smartev_ptr_t blk;
    smartev_ptr_t pa;
    smartev_ptr_t va;
    unsigned int w;
    unsigned int h;
    unsigned int size;
    unsigned int loff;  /* line offset0  w */
    unsigned int fmt;   /* HD_VIDEO_PXLFMT_*0  YUV420 */
} smartev_mem_t;

/*  */
/**
 * 
 * 
 * outin
 * outin
*/
typedef enum {
    SMARTEV_CRL_DIR_ALL         = 0x0,  /* (sdksdk) */
    SMARTEV_CRL_DIR_IN_TO_OUT   = 0x1,  /*  */
    SMARTEV_CRL_DIR_OUT_TO_IN   = 0x2   /*  */
} smartev_dir_t;

/*  */
typedef struct {
    smartev_bool_t enable;          /* 01 */
    smartev_sens_t sensitivity;     /* (1-100)bsp */
    smartev_pt_t pt[2];             /* ( 0-8192)bsp */
} smartev_human_rule_t;

/*  */
typedef struct {
    smartev_bool_t enable;          /* 01 */
    smartev_sens_t sensitivity;     /* (1-100)bsp */
    smartev_dir_t dir;              /*  */
    smartev_pt_t pt[2];             /* ( 0-8192)bsp */
} smartev_crl_rule_t;

/*  */
typedef struct {
    smartev_bool_t enable;          /* 01 */
    smartev_sens_t sensitivity;     /* (1-100)bsp */
    smartev_dir_t dir;              /*  */
    smartev_tcd_t time_cooldown;    /*  */
    smartev_category_t event_mask;     /*  */
    smartev_pt_t pt[4];         /* ( 0-8192)bsp */
} smartev_reg_rule_t;

/******* Fuction *******/
int smartev_init(void);
int smartev_destroy(void);
int smartev_pvdcnn_open(void);
int smartev_pvdcnn_close(void);
int smartev_pvdcnn_det(smartev_result_t *ev_r, int *out_num);
int smartev_pvdcnn_det_v2(smartev_mem_t *mem, smartev_result_t *ev_r, int *out_num);
int smartev_fdcnn_open(void);
int smartev_fdcnn_close(void);
int smartev_fdcnn_det(smartev_result_t *ev_r, int *out_num);
int smartev_fdcnn_det_v2(smartev_mem_t *mem, smartev_result_t *ev_r, int *out_num);
int smartev_motion_open(void);
int smartev_motion_close(void);
int smartev_motion_det();
int smartev_human_det(smartev_human_rule_t *rules, int rules_num, smartev_result_t *ev_r, int det_num, smartev_state_t *state);
int smartev_crossline_det(smartev_crl_rule_t *rules, int rules_num, smartev_result_t *ev_r, int det_num, smartev_state_t *state);
int smartev_region_det(smartev_reg_rule_t *rules, int rules_num, smartev_result_t *ev_r, int det_num, smartev_state_t *state);

#ifdef __cplusplus
}
#endif

#endif