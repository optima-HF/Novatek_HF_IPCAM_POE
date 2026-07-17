/************************************************************\
* Copyright (c)2012-2021, Shenzhen Sworix Technology Co., Ltd
* All Rights Reserved.
* 
* FileName: ini_parser.h
* Author: huangguoju
* Version: 1.0
* Date: 2022-11-26
* Description: 
* 
\************************************************************/


#ifndef __PAL_INI_PARSER_H__
#define __PAL_INI_PARSER_H__
#ifdef __cplusplus
extern "C" {
#endif

char *get_string_from_ini(char *title, char *key, char *filename);

int put_string_to_ini(char *title, char *key, char *filename, char *value);

int get_int_from_ini(char *title, char *key, char *filename);

int put_int_to_ini(char *title, char *key, char *filename, int value);

#ifdef __cplusplus
}
#endif

#endif //__PAL_INI_PARSER_H__


