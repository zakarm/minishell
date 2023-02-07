# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/02/07 10:58:03 by zmrabet           #+#    #+#              #
#    Updated: 2023/02/07 12:18:51 by zmrabet          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc 
CFLAGS = -Wall -Werror -Wextra 
RM = rm -rf

UTILS =  utils/ft_lstnew.c utils/ft_lstsize.c utils/ft_lstlast.c utils/ft_lstadd_back.c utils/str_functions.c utils/ft_split.c\
	utils/ft_strcmp.c
	
EXEC = execution/echo_exec.c execution/pwd_exec.c execution/exit_exec.c
PARS = parsing/env_functions.c

SRC = $(UTILS) $(PARS) $(EXEC) minishell.c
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
