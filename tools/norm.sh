echo "\033[0;35m ===================> main"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./main/shell_$USER.c
echo
echo "\033[0;35m ===================> parsing"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./parsing/
echo
echo "\033[0;35m ===================> execution"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./execution/
echo
echo "\033[0;35m ===================> utils"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./utils/
echo
echo "\033[0;35m ===================> signal"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./signal/
echo
echo "\033[0;35m ===================> include"
echo "\033[0;32m"
norminette -R CheckForbiddenSourceHeader ./include/
echo "\033[0;37m"