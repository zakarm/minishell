# minishell

Export:
*   export -> "declare ...", sorter, dynamic env (SHLVL, PWD, OLDPWD, )
*   export a ==> export(), a
    export a= ==> declare -x b="", env b=
    export a="" ==> declare -x b=""
    export a+="55" ==> 
    export a

cd:
*   HOME NOT SET
*   parent deleted

unset:
*   _= doesn't delete

echo:
*   -n -n -n -n, -nnnnnnn -nnnnnn same ==> -n

pwd:
*   parent deleted (dots app)

exit:
*   bash-3.2$ exit 1 2 
``` sh
    bash-3.2$ echo $?
    0
    bash-3.2$ lksdjgldksfgj
    bash: lksdjgldksfgj: command not found
    bash-3.2$ echo $?
    127
    bash-3.2$ <ENTER> 
    bash-3.2$ <ENTER> 
    bash-3.2$ <ENTER> 
    bash-3.2$ echo $?
    0
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ echo $?
    1
    bash-3.2$ sleep 10
    ^C
    bash-3.2$ echo $?
    130
```