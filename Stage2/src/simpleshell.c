#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/wait.h>
#include <fcntl.h>
#define MAX_BUFFER 1024                        // max line buffer
#define MAX_ARGS 64                            // max # args
#define SEPARATORS " \t\n"                     // token separators

int argloop(char ** args) { // This pattern was used way too many times, so I made it a function
    int len = 0;
    while (args[len] != NULL) {
        len++;
    }
    return len;
}

int ioscan(char ** args, int len[3]) { // everything just falls apart if there are multiple inputs or multiple outputs
    while (args[len[0]] != NULL) {
        if (!strcmp(args[len[0]], "<")) {
            if (len[2]) {
                printf("Error - multiple forks of the same type are not supported.\n");
                return 1;
            }
            len[2] = len[0];
        }
        else if ((!strcmp(args[len[0]], ">")||!strcmp(args[len[0]], ">>"))) {
            if (len[1]) {
                printf("Error - multiple forks of the same type are not supported.\n");
                return 1;
            }
            len[1] = len[0];
        }
        len[0]++;
    }
    return 0;
}

int tpass(char ** args) {
    int n[3] = {0}; // this is supposed to initialize all as 0, haven't had any problems
    if (ioscan(args, n) == 1) {
        return 1; // just kill it early and get back to shell activities, better than full errors and back to main shell. 
    }
    int bkg = 1; // when bkg is 1, background is off.
    if (!strcmp(args[n[0]-1], "&")) {
        bkg = 0;
        args[n[0]-1] = NULL;
    }
    pid_t pid = fork(); // this is the fork
    if (pid == 0) {
        if (n[2]) {
            if (!args[n[2] + 1]) { // this checks if the found < is at the end with no file after it
                printf("Error - tried to redirect nothing\n");
                exit(1);
            }
            int fs = open(args[n[2] + 1], O_RDONLY); // I prefer fopen
            if (fs < 0) {
                perror("input file error");
                exit(1);
            }
            dup2(fs, STDIN_FILENO);
            close(fs);
            args[n[2]] = NULL;
            args[n[2] + 1] = NULL; // dereferencing for the execvp
        }
        if (n[1]) {
            if (!args[n[1] + 1]) {
                printf("Error - tried to redirect to nothing\n");
                exit(1);
            }
            int fs = -1;
            if (!strcmp(args[n[1]], ">")) {
                fs = open(args[n[1] + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644 ); // This did my bloody head in to figure out.
            }
            else { // its almost the same, but it does need the different case
                fs = open(args[n[1] + 1], O_WRONLY | O_CREAT | O_APPEND, 0644 );
            }
            if (fs < 0) {
                perror("output file error");
                exit(1);
            }
            dup2(fs, STDOUT_FILENO);
            close(fs);
            args[n[1]] = NULL;
            args[n[1] + 1] = NULL;
        }
        execvp(args[0], args);
        perror("exec failure"); // I know this works, but it annoys me that it isnt tucked into some if block or something.
        exit(1);
    }
    else if (pid > 0) {
        if (bkg) { // This is correct as the bkg flag is 1 for off and 0 for on
            waitpid(pid, NULL, 0);
        }
    }
    else {
        perror("fork failure");
        exit(1);
    }
    return 0;
}

int dir(char ** args){
    int len = argloop(args);
    struct dirent * de;
    if (len>2) { // I would modulize these, but I want different messages for different commands.
        printf("Input error - enter no options for current, or enter desired path as one option\n");
        return 0;
    } // note that if you can somehow pass dir with 0 or negative args it will pass as ls
    DIR * dr; // I couldn't manage this ^^^
    if (len<2) {
        dr = opendir("."); // This works as ls if no args are given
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
    closedir(dr); // always remember to close
    return 0;
}

int echoloop(char ** args) {
    int len = argloop(args);
        if (len == 1) {
        printf("Input error - nothing to echo\n");
    }
    int i = 1;
    while (i<len) { // This is probably the only real use of len.
        printf("%s ", args[i]);
        i++;
    }
    printf("\n");
    return 0;
}

int tcd(char ** args) { // t means nothing, I hate function names under 3 characters
    int len = argloop(args);
    if (len != 2) {
        printf("Input error - expecting 1 argument, which is a path\n");
        return 0;
    }
    int n = chdir(args[1]); // I haven't scried chdir's operation too extentsively, this seems to work
    if (n != 0) {
        printf("Failure to find directory, check spelling\n"); // I bloody well hope its the spelling
        return 0;
    }
    return 0;
}

int tenviron(char ** args) {
    int len = argloop(args);
    if (len != 2) {
        printf("Input error - expecting 1 argument, which is an enviromental variable (e.g. PATH)\n");
        return 0;
    }
    char *n = getenv(args[1]);
    if (n == NULL) {
        printf("Failure to find variable, check spelling\n");
        return 0;
    }
    printf("%s\n", n);
    return 0;
}

int spause(char ** args) {
    int len = argloop(args);
    if (len > 2) { // REALLY should have caught that error, I threw in the functionality needing this as an afterthought and didn't test it
        printf("Input error - expecting either 1 positive integer as an argument, or no argument\n");
        return 0;
    }
    if (len == 2) {
        sleep(atoi(args[1]));
        return 0;
    }
    getchar();
    return 0;
}

int help(char ** args) { // most is copy pasted from the manual
    int len = argloop(args);
    if (len == 1) {
        printf("Welcome to simpleshell!\nCommand list -\ncd\nclr\ndir\nenviron\necho\nhelp\npause\nquit\n");
        return 0;
    }
    if (!strcmp(args[1],"cd")) {
        printf("will move cwd to target\n\ncd [target]\n\nexample invocations -\n-> cd ..\n-> cd /tmp\n");
        return 0;
    }
    if (!strcmp(args[1],"clr") || !strcmp(args[1],"clear")) {
        printf("clears the screen\n\nexample invocations -\n-> clr\n-> clear\n");
        return 0;
    }
    if (!strcmp(args[1],"dir")) {
        printf("shows a directory, invoke with no args to check current directory\n\ndir [target]\n\nexample invocations - \n-> dir\n->dir ./tmp\n-> ls\n-> ls ..\n");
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
        printf("pauses the program for n seconds, or until input if no args\n\npause [positive integer]\n\nexample invocations -\n-> pause 5\n-> pause 23\n-> pause\n");
        return 0;
    }
    if (!strcmp(args[1],"exit") || !strcmp(args[1],"quit")) {
        printf("exit the simpleshell program\n\nexample invocation -\n-> quit\n");
        return 0;
    }
    return 0; // almost forgot this, python dev at heart. Why return anything if you won't use it?
}

int main (int argc, char ** argv)
{
    FILE *tin = stdin;
    if (argc > 1) {
        tin = fopen(argv[1], "r");
        if (!tin) {
            perror("Failure to find batchfile");
            return 1;
        }
    }
    char buf[MAX_BUFFER];                      // line buffer
    char * args[MAX_ARGS];                     // pointers to arg strings
    char ** arg;                               // working pointer thru args
    const char * prompt = " -> ";                     // shell prompt
    char tmp[1024];
    /* keep reading input until "quit" command or eof of redirected input */

    while (1) { // had to screw with this for batchfiles. I think thats why it broke anyway.
        /* get command line from input */
        while (waitpid(-1, NULL, WNOHANG) > 0);
        if (tin == stdin) {
            getcwd(tmp, 1024);
            printf("%s%s", tmp, prompt); // write prompt
        }
        if (!fgets (buf, MAX_BUFFER, tin )) { // read a line
            break;
        }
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

            if (!strcmp(args[0],"quit") || !strcmp(args[0],"exit")) {  // "quit" command
                printf("exitting...\n");
                break;
            }
            
            if (!strcmp(args[0],"dir") || !strcmp(args[0], "ls")) {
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
            tpass(args);
            }
            }
    if (tin != stdin) {
        fclose(tin);
    }
    return 0; 
}
