#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>

#define SECRET_VERSION "V_0001"
#define SECRET_CODE    "123456"
#define MAX_ATTEMPTS 3
#define LOGIN_PATH "/bin/login"

void set_terminal_echo(int enable) {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    if (enable) {
        tty.c_lflag |= ECHO;
    } else {
        tty.c_lflag &= ~ECHO;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}

int authenticate() {
    char input[256];
    int attempts = 0;
    
    //printf("\n=== code verify,version:%s ===\n",SECRET_VERSION);
    
    //while (attempts < MAX_ATTEMPTS) 
	if(1)
	{
        //printf("code: (%d/%d): ", attempts + 1, MAX_ATTEMPTS);
		//printf("code: ");
        fflush(stdout);
        
        set_terminal_echo(0);  // close echo 
		while (1)
		{
			if (fgets(input, sizeof(input), stdin) == NULL)
			{
				set_terminal_echo(1);
				printf("\ninput err.\n");
				return 0;
			}
			
			input[strcspn(input, "\n")] = '\0';
			if (strlen(input) == 0)
			{
                //printf("\n");
				//printf("code: ");
				//fflush(stdout);
				continue;
			}
			
			break;
		}

        set_terminal_echo(1);  // open echo 
        printf("\n");
        

        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, SECRET_CODE) == 0) 
		{
            printf("verify suc!\n");
            return 1;
        } 
		else 
		{
            printf("verify failed!\n");
            return 0;
        }
    }
    
    return 0;
}

int main(int argc, char *argv[]) {
    // set signal,stop Ctrl+C 
    signal(SIGINT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    
    
    if (authenticate())
	{
        execl(LOGIN_PATH, "login", NULL);
        perror("run login failed.");
        return 1;
    } 
	else 
	{
        printf("close login\n");
        sleep(2);  
        return 1;
    }
}
