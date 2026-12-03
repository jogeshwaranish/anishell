
#include "sample_shell.h"


#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

char *cell_read_line(void) {
    char *buf;
    size_t bufsize;
    buf = NULL;
    printf(ANSI_COLOR_GREEN "anishell$ " ANSI_COLOR_RESET);

    if (getline(&buf, &bufsize, stdin) == -1) {
        if(feof(stdin)) {
            printf("EOF");
        }
        else {
            printf("Getline failed");
        }
    }
    return buf;
}




int main(void) 
{
    char *line;
    while((line = cell_read_line()) != NULL)
    {
        printf("\n");
        size_t index = 0;;
        char * av[20];
        char *temp;
        temp = strtok(line, " \t\n");
        while (temp != NULL) {
            av[index] = temp;
            index++;
            temp = strtok(NULL, " \t\n");
        }
        av[index] = NULL;
        pid_t pid = fork();
        if (pid == 0) {
            if (execvp(av[0], av) == -1) {
                printf(ANSI_COLOR_RED "Error executing command\n" ANSI_COLOR_RESET);
                exit(1);
            } else {
                execvp(av[0], av);
                printf("\n");
                exit(1);
            }
        } else {
            int status;
            waitpid(pid, &status, 0);
        }


    }

}