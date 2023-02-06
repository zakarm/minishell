NAME = minishell
CC = cc 
CFLAGS = -Wall -Werror -Wextra 
RM = rm -rf

UTILS =  utils/ft_lstnew.c utils/ft_lstsize.c utils/ft_lstlast.c utils/ft_lstadd_back.c utils/str_functions.c
EXEC = execution/echo_exec.c execution/pwd_exec.c

SRC = $(UTILS) $(EXEC) minishell.c
BSRC = 

OBJ = $(SRC:.c=.o)
BOBJ = $(BSRC:.c=.o)

W = $(shell tput -Txterm setaf 7)
R = $(shell tput -Txterm setaf 1)
Y = $(shell tput -Txterm setaf 3)

all : $(NAME)

$(NAME) : $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $@ -lreadline
	@echo "$(Y)Generate  ...$(W)" $@ "executable"
	@echo ""
	@echo "███$(R)╗$(W)   ███$(R)╗$(W)██$(R)╗$(W)███$(R)╗$(W)   ██$(R)╗$(W)██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)  ██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)     ██$(R)╗$(W)"
	@echo "████$(R)╗$(W) ████$(R)║$(W)██$(R)║$(W)████$(R)╗$(W)  ██$(R)║$(W)██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)  ██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)     ██$(R)║$(W)"
	@echo "██$(R)╔$(W)████$(R)╔$(W)██$(R)║$(W)██$(R)║$(W)██$(R)╔$(W)██$(R)╗ $(W)██$(R)║$(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)║$(W)█████$(R)╗  $(W)██$(R)║     $(W)██$(R)║$(W)"
	@echo "██$(R)║╚$(W)██$(R)╔╝$(W)██$(R)║$(W)██$(R)║$(W)██$(R)║╚$(W)██$(R)╗$(W)██$(R)║$(W)██$(R)║╚════$(W)██$(R)║$(W)██$(R)╔══$(W)██$(R)║$(W)██$(R)╔══╝  $(W)██$(R)║     $(W)██$(R)║$(W)"
	@echo "██$(R)║ ╚═╝ $(W)██$(R)║$(W)██$(R)║$(W)██$(R)║ ╚$(W)████$(R)║$(W)██$(R)║$(W)███████$(R)║$(W)██$(R)║  $(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)╗$(W)███████$(R)╗$(W)"
	@echo "$(R)╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝$(W)"     

%.o : %.c
	@$(CC) $(CFLAGS) -c $< -o $@ 
	@echo "$(Y)Compiling ..." $< $(W) "to "$@

clean : 
	$(RM) $(OBJ)

fclean : clean
	$(RM) $(NAME)

re : fclean	all

.PHONY : all clean bonus fclean re
