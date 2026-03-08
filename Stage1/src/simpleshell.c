#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#define MAX_BUFFER 1024                        // max line buffer
#define MAX_ARGS 64                            // max # args
#define SEPARATORS " \t\n"                     // token separators

int dir(char ** args){
    struct dirent * de;
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
    if (len>2) {
        printf("Input error - enter no options for current, or enter desired path as one option\n");
        return 0;
    }
    DIR * dr;
    if (len<2) {
        dr = opendir(".");
    }
    else {
        dr = opendir(args[1]);
    }
    if (dr == NULL) {
        printf("Failure to find directory, check spelling\n");
        return 0;
    }
    while ((de = readdir(dr)) != NULL){
        printf("%s\n", de->d_name);
    }
    closedir(dr);
    return 0;
}

int echoloop(char ** args) {
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
        if (len == 1) {
        printf("Input error - nothing to echo\n");
    }
    int i = 1;
    while (i<len) {
        printf("%s ", args[i]);
        i++;
    }
    printf("\n");
    return 0;
}

int tcd(char ** args) { // t means nothing, I hate function names under 3 characters
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
        if (len != 2) {
        printf("Input error - expecting 1 argument, which is a path\n");
        return 0;
    }
    int n = chdir(args[1]);
    if (n != 0) {
        printf("Failure to find directory, check spelling\n");
        return 0;
    }
    return 0;
}

int tenviron(char ** args) {
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
    if (len != 2) {
        printf("Input error - expecting 1 argument, which is an enviromental variable (e.g. PATH)\n");
        return 0;
    }
    char *n = getenv(args[2]);
    if (n == NULL) {
        printf("Failure to find variable, check spelling");
        return 0;
    }
    printf("%s\n", n);
    return 0;
}

int spause(char ** args) {
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
    if (len != 2) {
        printf("Input error - expecting 1 argument, which is a positive integer\n");
        return 0;
    }
    sleep(atoi(argv[1]));
    return 0;
}

int help(char ** args) {
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
    if (len == 1) {
        printf("Welcome to simpleshell!\nCommand list -\ncd\nclr\ndir\nenviron\necho\nhelp\npause\nquit\n");
        return 0;
    }
    if (!strcmp(args[1],"cd")) {
        printf("will move cwd to target\n\ncd [target]\n\nexample invocations -\n-> cd ..\n-> cd /tmp\n");
        return 0;
    }
    if (!strcmp(args[1],"clr") || strcmp(args[1],"clear")) {
        printf("clears the screen\n\nexample invocations -\n-> clr\n-> clear\n");
        return 0;
    }
    if (!strcmp(args[1],"dir")) {
        printf("shows a directory, invoke with no args to check current directory\n\ndir [target]\n\nexample invocations - \n-> dir\n->dir ./tmp\n");
        return 0;
    }
    if (!strcmp(args[1],"environ")) {
        printf("looks for an enviromental variable of the specified name.\n\nenviron [target]\n\nexample invocations -\n-> environ HOME\n-> environ PATH\n");
        return 0;
    }
    if (!strcmp(args[1],"echo")) {
        printf("echoes any arguments as stdout inline\n\nexample invocations -\n-> echo full sentence\n-> echo this\n");
        return 0;
    }
    if (!strcmp(args[1],"help") || !strcmp(args[1],"h")) {
        printf("shows the information in the manual\n\nhelp [command]\n\nexample invocations -\n-> help\n-> h\n-> help cd\n");
        return 0;
    }
    if (!strcmp(args[1],"pause")) {
        printf("pauses the program for n seconds\n\npause [positive integer]\n\nexample invocations -\n-> pause 5\n-> pause 23\n");
        return 0;
    }
    if (!strcmp(args[1],"exit") || !strcmp(args[1],"quit")) {
        printf("exit the simpleshell program\n\nexample invocation -\n-> quit\n");
        return 0;
    }
    return 0;
}

int main (int argc, char ** argv)
{
    FILE *input = stdin;
    if (argc > 1) {
        input = fopen(argv[1], "r");
        if (!input) {
            perror("Batch file open failed");
            return 1;
        }
    }
    char buf[MAX_BUFFER];                      // line buffer
    char * args[MAX_ARGS];                     // pointers to arg strings
    char ** arg;                               // working pointer thru args
    const * char prompt = " ->";                     // shell prompt
    char tmp[105];
    /* keep reading input until "quit" command or eof of redirected input */

    while (!feof(input)) { 
        /* get command line from input */
        if (input == stdin) {
            getcwd(tmp, 105);
            strcat(tmp, prompt);
            fputs (tmp, stdout); // write prompt
        }
        if (fgets (buf, MAX_BUFFER, input )) { // read a line
            /* tokenize the input into args array */
            arg = args;
            *arg++ = strtok(buf,SEPARATORS);   // tokenise input

            while ((*arg++ = strtok(NULL,SEPARATORS)));

            // last entry will be NULL 

            if (args[0]) {                     // if there's anything there
                /* check for internal/external command */
                if (!strcmp(args[0],"clear") || !strcmp(args[0],"clr")) { // "clear" command
                    system("clear");
                    continue;
                }

                if (!strcmp(args[0],"quit") || !strcmp(args[0],"exit"))   // "quit" command
                    printf("quitting...\n");
                    break;
            
                if (!strcmp(args[0],"dir")) {
                    dir(args);
                    continue;
                }

                if (!strcmp(args[0],"echo")) {
                    echoloop(args);
                    continue;
                }

                if (!strcmp(args[0],"cd")) {
                    tcd(args);
                    continue;
                }

                if (!strcmp(args[0],"environ")) {
                    tenviron(args);
                    continue;
                }

                if (!strcmp(args[0],"help") || !strcmp(args[0],"h")) {
                    help(args);
                    continue;
                }

                if (!strcmp(args[0],"pause")) {
                    spause(args);
                    continue;
                }
                /* else pass command onto OS (or in this instance, print them out) */
                arg = args;
                while (*arg) {
                    fprintf(stdout,"%s ",*arg++);
                    fputs ("\n", stdout);
                }
            }
        }
    }
    if (input != stdin) {
        fclose(input);
    }
    return 0; 
}

