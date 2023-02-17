# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/02/07 10:58:03 by zmrabet           #+#    #+#              #
#    Updated: 2023/02/17 20:02:45 by ael-mouz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc 
CFLAGS = -Wall -Werror -Wextra -g -O1
RM = rm -rf

UTILS =	./utils/ft_lstnew.c \
		./utils/ft_lstsize.c \
		./utils/ft_lstlast.c \
		./utils/ft_lstadd_back.c \
		./utils/str_functions.c \
		./utils/ft_puts.c \
		./utils/ft_split.c \
		./utils/ft_strcmp.c \
		./utils/ft_isalnum.c \
		./utils/ft_lstclear.c \
		./utils/ft_matclear.c \
		./utils/get_next_line.c \
		./utils/get_next_line_utils.c \
		./utils/ft_strtrim.c \

EXEC =	./execution/echo_exec.c \
		./execution/pwd_exec.c \
		./execution/exit_exec.c \
		./parsing/ft_lexer_file.c \
		./parsing/ft_heredoc.c \

PARS =	./parsing/env_functions.c \
		./parsing/expend_double_q.c \
		./parsing/expend_variable.c \
		./parsing/ft_error_checker_utils_2.c \
		./parsing/ft_tokenizer_utils.c \
		./parsing/ft_error_checker.c \
		./parsing/ft_lexer.c \
		./parsing/ft_remove.c \
		./parsing/ft_error_checker_utils.c \
		./parsing/ft_tokenizer.c \
		./parsing/ft_join_nodes.c \
		./parsing/ft_command_line.c \


SIG =	./signal/ft_signal.c

SRC = $(RED) $(UTILS) $(PARS) $(EXEC) $(SIG)  minishell.c
# BSRC = 

OBJ = $(SRC:.c=.o)
# BOBJ = $(BSRC:.c=.o)

W = $(shell tput -Txterm setaf 7)
R = $(shell tput -Txterm setaf 1)
Y = $(shell tput -Txterm setaf 3)

READLINE_L = $(shell brew --prefix readline)/lib
READLINE_I = $(shell brew --prefix readline)/include

all : $(NAME)

# $(NAME) : $(OBJ)
# 	@$(CC) $(CFLAGS) $(OBJ) -o $@ -lreadline  -L /Users/zmrabet/.brew/opt/readline/lib
# 	@echo "$(Y)Generate  ... $@$(W)"  "executable"
# 	@echo ""
# 	@echo "███$(R)╗$(W)   ███$(R)╗$(W)██$(R)╗$(W)███$(R)╗$(W)   ██$(R)╗$(W)██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)  ██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)     ██$(R)╗$(W)"
# 	@echo "████$(R)╗$(W) ████$(R)║$(W)██$(R)║$(W)████$(R)╗$(W)  ██$(R)║$(W)██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)  ██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)     ██$(R)║$(W)"
# 	@echo "██$(R)╔$(W)████$(R)╔$(W)██$(R)║$(W)██$(R)║$(W)██$(R)╔$(W)██$(R)╗ $(W)██$(R)║$(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)║$(W)█████$(R)╗  $(W)██$(R)║     $(W)██$(R)║$(W)"
# 	@echo "██$(R)║╚$(W)██$(R)╔╝$(W)██$(R)║$(W)██$(R)║$(W)██$(R)║╚$(W)██$(R)╗$(W)██$(R)║$(W)██$(R)║╚════$(W)██$(R)║$(W)██$(R)╔══$(W)██$(R)║$(W)██$(R)╔══╝  $(W)██$(R)║     $(W)██$(R)║$(W)"
# 	@echo "██$(R)║ ╚═╝ $(W)██$(R)║$(W)██$(R)║$(W)██$(R)║ ╚$(W)████$(R)║$(W)██$(R)║$(W)███████$(R)║$(W)██$(R)║  $(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)╗$(W)███████$(R)╗$(W)"
# 	@echo "$(R)╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝$(W)"

# %.o : %.c minishell.h
# 	@$(CC) $(CFLAGS) -I /Users/zmrabet/.brew/opt/readline/include  -c $< -o $@ 
# 	@echo "$(Y)Compiling ..." $< $(W) "to "$@ 

$(NAME) : $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $@ -lreadline  -L $(READLINE_L)
	@echo "$(Y)Generate  ... $@$(W)"  "executable"
	@echo ""
	@echo "███$(R)╗$(W)   ███$(R)╗$(W)██$(R)╗$(W)███$(R)╗$(W)   ██$(R)╗$(W)██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)  ██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)     ██$(R)╗$(W)"
	@echo "████$(R)╗$(W) ████$(R)║$(W)██$(R)║$(W)████$(R)╗$(W)  ██$(R)║$(W)██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)  ██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)     ██$(R)║$(W)"
	@echo "██$(R)╔$(W)████$(R)╔$(W)██$(R)║$(W)██$(R)║$(W)██$(R)╔$(W)██$(R)╗ $(W)██$(R)║$(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)║$(W)█████$(R)╗  $(W)██$(R)║     $(W)██$(R)║$(W)"
	@echo "██$(R)║╚$(W)██$(R)╔╝$(W)██$(R)║$(W)██$(R)║$(W)██$(R)║╚$(W)██$(R)╗$(W)██$(R)║$(W)██$(R)║╚════$(W)██$(R)║$(W)██$(R)╔══$(W)██$(R)║$(W)██$(R)╔══╝  $(W)██$(R)║     $(W)██$(R)║$(W)"
	@echo "██$(R)║ ╚═╝ $(W)██$(R)║$(W)██$(R)║$(W)██$(R)║ ╚$(W)████$(R)║$(W)██$(R)║$(W)███████$(R)║$(W)██$(R)║  $(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)╗$(W)███████$(R)╗$(W)"
	@echo "$(R)╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝$(W)"
	
%.o : %.c minishell.h
	@$(CC) $(CFLAGS) -I $(READLINE_I)  -c $< -o $@
	@echo "$(Y)Compiling ..." $< $(W) "to "$@ 

clean : 
	@$(RM) $(OBJ)
	@echo ""
	@echo "[$(R)Delete Object Files : $(W)$(OBJ)]"

fclean : clean
	@$(RM) $(NAME)
	@echo ""
	@echo "[$(R)Delete Executable File : $(W)$(NAME)]"

re : fclean	all

.PHONY : all clean bonus fclean re
