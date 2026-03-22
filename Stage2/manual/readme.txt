    fork/exec

unrecognised commands will be handed off to the shell. This can be done in the background with &. Input/output redirection is supported with <, >, and >>. < takes input from a file, > and >> both output to a file, with > truncating and >> appending (only if the file exists). It should be noted that the use of multiple of one type is not supported. The &, <, >, and >> operators are not supported for internal commands.

example invocations
-> copy file
-> grep "xxx" < input_file > output_file &

    cd

will move cwd to target

cd [target]

example invocations -
-> cd ..
-> cd /tmp


    clear

clears the screen

example invocations -
-> clr
-> clear


    dir

shows a directory, invoke with no args to check current directory

dir [target]

example invocations - 
-> dir
-> dir ./tmp
-> ls
-> ls ..


    environ

looks for an enviromental variable of the specified name.

environ [target]

example invocations - 
-> environ HOME
-> environ PATH


    echo

echoes any arguments as stdout inline

example invocations -
-> echo "string"
-> echo full sentence
-> echo this


    help

shows the information in the manual

help [command]

example invocations -
-> help
-> h
-> help cd


    pause

pauses the program for n seconds, or until input if no args

pause [positive integer]

example invocations -
-> pause 5
-> pause 23
-> pause

    quit

exit the simpleshell program

example invocation -
-> quit
