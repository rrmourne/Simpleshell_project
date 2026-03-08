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
    int len =  sizeof(args) / sizeof(args[0]);
    if (len>2) {
        printf("Input error - enter no options for current, or enter desired path as one option\n");
        return 0;
    }
    if (len<2) {
        DIR *dr = opendir(".");
    }
    else {
        DIR *dr = opendir(args[1]);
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
    int len =  sizeof(args) / sizeof(args[0]);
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
    int len =  sizeof(args) / sizeof(args[0]);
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

environ(char ** args) {
    int len =  sizeof(args) / sizeof(args[0]);
    if (len != 2) {
        printf("Input error - expecting 1 argument, which is an enviromental variable (e.g. PATH)\n");
        return 0;
    }
    char *n = getenv(argv[2]);
    if (n == NULL) {
        printf("Failure to find variable, check spelling");
        return 0;
    }
    printf("%s\n", n);
    return 0;
}

int main (int argc, char ** argv)
{
    char buf[MAX_BUFFER];                      // line buffer
    char * args[MAX_ARGS];                     // pointers to arg strings
    char ** arg;                               // working pointer thru args
    const char prompt = " ->";                     // shell prompt
    char tmp[105];
    /* keep reading input until "quit" command or eof of redirected input */

    while (!feof(stdin)) { 
        /* get command line from input */
        tmp = getcwd(tmp, 105);
        strcat(tmp, prompt)
        fputs (tmp, stdout); // write prompt

        if (fgets (buf, MAX_BUFFER, stdin )) { // read a line
            /* tokenize the input into args array */
            arg = args;
            *arg++ = strtok(buf,SEPARATORS);   // tokenise input

            while ((*arg++ = strtok(NULL,SEPARATORS)));

            // last entry will be NULL 

            if (args[0]) {                     // if there's anything there
                /* check for internal/external command */
                if (!strcmp(args[0],"clear")) { // "clear" command
                    system("clear");
                    continue;
                }
                if (!strcmp(args[0],"clr")) { // "clear" alias
                    system("clear");
                    continue;
                }

                if (!strcmp(args[0],"quit"))   // "quit" command
                    printf("exiting...\n")
                    break;                     // break out of 'while' loop
            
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
                    environ(args);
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
    return 0; 
}

