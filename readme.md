# Minishell
collab with <a href="[https://www.google.com/](https://github.com/ael-mouz)" target="_blank">Google</a>

The existence of shells is linked to the very existence of IT. 
At the time, all developers agreed that communicating with a computer using aligned 1/0 switches was seriously irritating. 

It was only logical that they came up with the idea of creating a software to communicate with a computer using interactive lines of commands in a language somewhat close to the human language. 

Thanks to Minishell, you’ll be able to travel through time and come back to problems people faced when Windows didn’t exist.

It's written in C !

## Project Rules 📝 :
### Details :
|Rules|Details|
|--|--|
|Program name|minishell  |
| Turn in files |Makefile, *.h, *.c  |
|Makefile|NAME, all, clean, fclean, re|
|Arguments||
|External functs.|readline, rl_clear_history, rl_on_new_line, rl_replace_line, rl_redisplay, add_history, printf, malloc, free, write, access, open, read, close, fork, wait, waitpid, wait3, wait4, signal, sigaction, sigemptyset, sigaddset, kill, exit, getcwd, chdir, stat, lstat, fstat, unlink, execve, dup, dup2, pipe, opendir, readdir, closedir, strerror, perror, isatty, ttyname, ttyslot, ioctl, getenv, tcsetattr, tcgetattr, tgetent, tgetflag, tgetnum, tgetstr, tgoto, tputs|
|Libft authorized|Yes|
|Description|Write a shell|


## Concepts 🔥 :

A minishell is a simplified version of a Unix shell, which is a command-line interface used to interact with the operating system. Building a minishell involves writing a program in a programming language such as C or Python that emulates some of the basic features of a shell.

Here are some steps you can take to build a minishell:

1.  Read up on how a shell works: To build a minishell, you need to understand the basic functionality of a shell. This includes how to read user input, how to parse commands, and how to execute them.
    
2.  Write a parser: A shell needs to be able to parse user input into individual commands and arguments. You can write your own parser using regular expressions or a parsing library such as Lex and Yacc.
    
3.  Implement built-in commands: A shell typically has some built-in commands such as cd, echo, and exit. You will need to implement these commands in your minishell.
    
4.  Implement command execution: Your minishell needs to be able to execute external commands such as ls, grep, and cat.
    
5.  Handle pipes and redirects: A shell allows users to pipe the output of one command to another, or redirect input or output to files. You will need to implement these features in your minishell.
    
6.  Add additional features: You can add additional features to your minishell such as tab completion, command history, and aliases.
    
7.  Test your minishell: Once you have implemented all the features you want, you should test your minishell to make sure it works correctly.
    

Building a minishell can be a challenging but rewarding project that will help you learn more about how operating systems and shells work.

in our minishell we are using c as programming language !

## First Step 1️⃣ :

1. the first step is to read the input from user, to do this you can us readline function !

>The `readline()` function in C is a library function that provides a convenient way to read input from the user in a command-line interface. It is part of the GNU Readline library and is typically used in Unix-like systems.

>The `readline()` function reads a line of text from the user and returns a pointer to a string containing the text. It takes a single argument, which is a prompt to display to the user before reading input. The user's input is then stored in a buffer and can be accessed through the returned pointer.
>
>
> Here is an example of how to use the `readline()` function:
