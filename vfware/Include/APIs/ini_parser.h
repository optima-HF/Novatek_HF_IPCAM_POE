/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: ini_parser.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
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


