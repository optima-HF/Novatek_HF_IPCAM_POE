/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: log.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_LOG_H__
#define __PAL_LOG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>


// 
#define MAIN_LOG_PATH  "/mnt/SDdir/app.log"  // SD
#define BALUP_LOG_PATH "/var/app.log"    // 
#define CHECK_MAIN_LOG_FILE  "/mnt/SDdir/export_log"  // SDSD

// 
typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL,
    LOG_LEVEL_CAPTURED  // 
} LogLevel;

// 
typedef struct {
    FILE* log_file;          // 
    char primary_path[256];  // 
    char backup_path[256];   // 
    char check_file[256];    // 
    bool console_output;      // 
    LogLevel min_level;       // 
    pthread_mutex_t lock;     // 
    int stdout_pipe[2];      // stdout
    FILE* old_stdout;        // stdout
    pthread_t redirect_thread; // 
    bool redirect_running;    // 
    bool use_backup;         // 
    time_t last_check_time;  // 
    int check_interval;      // 
    size_t primary_max_size; // 
    size_t backup_max_size;  // 
    size_t current_file_size; // 
    bool is_initialized;     // 
    bool mutex_initialized;  // 
} LogConfig;

// 
int SystemLogInit(const char* primary_log_path, const char* backup_log_path, const char* check_file_path, LogLevel min_level);

// 
int SystemLogDestory(void);

// 
void log_write_msg(LogLevel level, const char* format, ...);

// /
void log_set_console_output(bool enable);

// 
int log_start_capture_stdout(void);

// 
void log_stop_capture_stdout(void);

// 
int log_reopen(void);

// 
int log_check_primary_path(void);

// 
void log_set_check_interval(int seconds);

// 
void log_set_primary_max_size(size_t size);

// 
void log_set_backup_max_size(size_t size);

#ifdef __cplusplus
}
#endif

#endif // __PAL_LOG_H__