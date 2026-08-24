#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>

#define PIPE_FILE       "/var/output_pipe_file"
#define MODE_FILE       "/var/output_mode"
#define OUTPUT_FILES     "/mnt/SDdir/output.log"


typedef enum {
    OUTPUT_NULL = 0,    // /dev/null
    OUTPUT_SCREEN = 1,  // 
    OUTPUT_FILE = 2     // 
} OutputMode;


static volatile int running = 1;


void signal_handler(int sig) {
    if (sig == SIGINT || sig == SIGTERM) {
        running = 0;
    }
}


OutputMode read_output_mode() {
    FILE *fp = fopen(MODE_FILE, "r");
    if (fp == NULL) {

        fp = fopen(MODE_FILE, "w");
        if (fp) {
            fprintf(fp, "0");
            fclose(fp);
        }
        return OUTPUT_NULL;
    }
    
    char mode_str[10];
    if (fgets(mode_str, sizeof(mode_str), fp) == NULL) {
        fclose(fp);
        return OUTPUT_NULL;
    }
    
    fclose(fp);
    

    mode_str[strcspn(mode_str, "\n")] = 0;
    
    int mode = atoi(mode_str);
    
    switch (mode) {
        case OUTPUT_NULL:
            return OUTPUT_NULL;
        case OUTPUT_SCREEN:
            return OUTPUT_SCREEN;
        case OUTPUT_FILE:
            return OUTPUT_FILE;
        default:
            return OUTPUT_NULL;
    }
}


void process_pipe_data(int pipe_fd, OutputMode mode) {
    char buffer[4096];
    ssize_t bytes_read;
    static FILE *out_fp = NULL;
    

    if(mode != OUTPUT_FILE && out_fp!=NULL)
    {
        
        fclose(out_fp);
        out_fp = NULL;
    }

    switch (mode) {
        case OUTPUT_NULL:

            do
            {
                bytes_read = read(pipe_fd, buffer, sizeof(buffer));
            } while (bytes_read > 0);
            
            break;
            
        case OUTPUT_SCREEN:
            //  1
            while ((bytes_read = read(pipe_fd, buffer, sizeof(buffer))) > 0)
            {
                write(1, buffer, bytes_read);
            }
            break;
            
        case OUTPUT_FILE: {

            if(out_fp == NULL)
                out_fp = fopen(OUTPUT_FILES, "a");
            if (out_fp == NULL) {

                while ((bytes_read = read(pipe_fd, buffer, sizeof(buffer))) > 0) {

                }
                break;
            }
            
            while ((bytes_read = read(pipe_fd, buffer, sizeof(buffer))) > 0) 
            {
                fwrite(buffer, 1, bytes_read, out_fp);
            }
            
            break;
        }
            
        default:

            while ((bytes_read = read(pipe_fd, buffer, sizeof(buffer))) > 0) {

            }
            break;
    }

}

int main() {
    if (mkfifo(PIPE_FILE, 0666) == -1) {
        if (errno != EEXIST) {
            perror("mkfifo failed");
            return 1;
        }
    }
    int pipe_fd = -1;

    OutputMode current_mode = read_output_mode();
    while (running)
    {
        //pipe_fd = open(PIPE_FILE, O_RDONLY); // , 
        pipe_fd = open(PIPE_FILE, O_RDWR | O_NONBLOCK);    //  
        if (pipe_fd == -1) {
            if (errno == EINTR) {

                continue;
            }
            perror("open pipe failed");
            sleep(1);  // 
            continue;
        }
        break;
    }
    //fcntl(pipe_fd, F_SETFL, O_NONBLOCK);
    

    while (running) 
    {

        if (access(PIPE_FILE, F_OK) == -1) {
            fprintf(stderr, "Pipe file does not exist, exiting...\n");
            break;
        }
        

        current_mode = read_output_mode();
        

        process_pipe_data(pipe_fd, current_mode);
        
        
        // CPU
        usleep(100000);  // 10ms
    }

    close(pipe_fd);
    

    unlink(PIPE_FILE);
    
    return 0;
}