# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/02/07 10:58:03 by zmrabet           #+#    #+#              #
#    Updated: 2023/02/26 16:34:46 by zmrabet          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	minishell
CC			=	cc
CFLAGS		=	-Wall -Werror -Wextra -g -O1 #-fsanitize=address
RM			=	rm -rf
BIN			=	obj/
m			=	"commit"
W			=	$(shell tput -Txterm setaf 7)
R			=	$(shell tput -Txterm setaf 1)
Y			=	$(shell tput -Txterm setaf 3)
READLINE_L	=	$(shell brew --prefix readline)/lib
READLINE_I	=	$(shell brew --prefix readline)/include

BANNER		= 	"\t███$(R)╗$(W)   ███$(R)╗$(W)██$(R)╗$(W)███$(R)╗$(W)   ██$(R)╗$(W)██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)  ██$(R)╗$(W)███████$(R)╗$(W)██$(R)╗$(W)     ██$(R)╗$(W)\n"\
				"\t████$(R)╗$(W) ████$(R)║$(W)██$(R)║$(W)████$(R)╗$(W)  ██$(R)║$(W)██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)  ██$(R)║$(W)██$(R)╔════╝$(W)██$(R)║$(W)     ██$(R)║$(W)\n"\
				"\t██$(R)╔$(W)████$(R)╔$(W)██$(R)║$(W)██$(R)║$(W)██$(R)╔$(W)██$(R)╗ $(W)██$(R)║$(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)║$(W)█████$(R)╗  $(W)██$(R)║     $(W)██$(R)║$(W)\n"\
				"\t██$(R)║╚$(W)██$(R)╔╝$(W)██$(R)║$(W)██$(R)║$(W)██$(R)║╚$(W)██$(R)╗$(W)██$(R)║$(W)██$(R)║╚════$(W)██$(R)║$(W)██$(R)╔══$(W)██$(R)║$(W)██$(R)╔══╝  $(W)██$(R)║     $(W)██$(R)║$(W)\n"\
				"\t██$(R)║ ╚═╝ $(W)██$(R)║$(W)██$(R)║$(W)██$(R)║ ╚$(W)████$(R)║$(W)██$(R)║$(W)███████$(R)║$(W)██$(R)║  $(W)██$(R)║$(W)███████$(R)╗$(W)███████$(R)╗$(W)███████$(R)╗$(W)\n"\
				"\t$(R)╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝$(W)\n"\
				"\t                                            by $(R)zmrabet$(W) && $(R)ael-mouz$(W)\n"\

UTILS 		=	utils/ft_lstnew.c \
				utils/ft_lstsize.c \
				utils/ft_lstlast.c \
				utils/ft_lstadd_back.c \
				utils/str_functions.c \
				utils/ft_puts.c \
				utils/ft_split.c \
				utils/ft_strcmp.c \
				utils/ft_isalnum.c \
				utils/ft_lstclear.c \
				utils/ft_matclear.c \
				utils/get_next_line.c \
				utils/get_next_line_utils.c \
				utils/ft_strtrim.c \
				utils/ft_atoi.c \
				utils/ft_itoa.c \

EXEC		=	execution/echo_exec.c \
				execution/pwd_exec.c \
				execution/exit_exec.c \
				execution/export_exec.c \
				execution/ft_main_exec.c \
				execution/ft_dynamic_var.c \
				execution/cd_exec.c \
				execution/unset_exec.c \
				execution/ft_execution_utils.c \

PARS		=	parsing/env_functions.c \
				parsing/expand_variable_utils.c \
				parsing/expend_double_q.c \
				parsing/expend_variable.c \
				parsing/ft_command_line_utils.c \
				parsing/ft_command_line.c \
				parsing/ft_error_checker_utils_2.c \
				parsing/ft_error_checker_utils.c \
				parsing/ft_error_checker.c \
				parsing/ft_heredoc.c \
				parsing/ft_join_nodes_utils.c \
				parsing/ft_join_nodes.c \
				parsing/ft_join_delimiter.c \
				parsing/ft_lexer_file.c \
				parsing/ft_lexer.c \
				parsing/ft_open_file.c \
				parsing/ft_remove.c \
				parsing/ft_tokenizer_utils.c \
				parsing/ft_tokenizer.c \

SIG			=	signal/ft_signal.c

MAIN		=	$(addprefix main/shell_,$(USER)).c

SRC			=	$(RED) $(UTILS) $(PARS) $(EXEC) $(SIG) $(MAIN) #minishell_aimen.c #minishell_zaka.c #minishell.c

OBJ			=	$(addprefix $(BIN),$(SRC:.c=.o))

HEADER		=	include/minishell.h

all : $(NAME)

$(NAME) : $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $@ -lreadline  -L $(READLINE_L)
	@echo
	@echo "$(Y)Generate  ... $@$(W)"  "executable"
	@clear
	@echo
	@echo $(BANNER)

$(BIN)%.o : %.c $(HEADER)
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -I $(READLINE_I)  -c $< -o $@
	@clear
	@printf "$(R){$(W) $(Y)Compiling ... %-30s $(W) to %s $(R)}$(W)\r" $< $@

clean :
	@$(RM) $(OBJ)
	@echo
	@echo "[$(R)Delete Object Files : $(W)$(OBJ)]"

fclean : clean
	@$(RM) $(NAME)
	@echo
	@echo "[$(R)Delete Executable File : $(W)$(NAME)]"
	@echo

re : fclean	all

git : fclean
	git status
	git add .
	git status
	git commit -m "$(m)"
	git push

norm : 
	@./tools/norm.sh

.SILENT : $(NAME)

.PHONY : all clean bonus fclean re
