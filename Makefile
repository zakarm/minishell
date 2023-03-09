# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/02/07 10:58:03 by zmrabet           #+#    #+#              #
#    Updated: 2023/03/09 19:01:30 by zmrabet          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	minishell
CC			=	cc
CFLAGS		=	-Wall -Werror -Wextra -g -O1 #-fsanitize=address #-O1 #-fsanitize=address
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

UTILS 		=	utils/ft_str_functions_1.c \
				utils/ft_str_functions_2.c \
				utils/ft_cmd_functions.c \
				utils/ft_lst_functions.c \
				utils/ft_cast_functions.c \
				utils/ft_print_in_stderr.c \
				utils/ft_puts.c \
				utils/ft_split.c \
				utils/ft_strtrim.c \

EXEC		=	execution/ft_cd_exec.c \
				execution/ft_dynamic_var.c \
				execution/ft_echo_exec.c \
				execution/ft_env_exec.c \
				execution/ft_execution_utils.c \
				execution/ft_execution.c \
				execution/ft_exit_exec.c \
				execution/ft_export_exec.c \
				execution/ft_export_utils.c \
				execution/ft_export_utils_two.c \
				execution/ft_unset_exec.c \
				execution/ft_main_exec.c \
				execution/ft_open_files_exc.c \
				execution/ft_pipe_redir_utils.c \
				execution/ft_pwd_exec.c \
				execution/ft_exec_command.c \

PARS		=	parsing/ft_command_line_file.c \
				parsing/ft_command_line.c \
				parsing/ft_env_functions.c \
				parsing/ft_error_checker_utils_2.c \
				parsing/ft_error_checker_utils.c \
				parsing/ft_error_checker.c \
				parsing/ft_expend_double_q.c \
				parsing/ft_expend_variable.c \
				parsing/ft_heredoc.c \
				parsing/ft_join_delimiter.c \
				parsing/ft_join_nodes_utils.c \
				parsing/ft_join_nodes.c \
				parsing/ft_lexer.c \
				parsing/ft_remove.c \
				parsing/ft_tokenizer_utils.c \
				parsing/ft_tokenizer.c \

SIG			=	signal/ft_signal.c

# MAIN		=	$(addprefix main/shell_,$(USER)).c
MAIN		=	main/minishell.c

SRC			=	$(RED) $(UTILS) $(PARS) $(EXEC) $(SIG) $(MAIN)

OBJ			=	$(addprefix $(BIN),$(SRC:.c=.o))

HEADER		=	include/minishell.h include/execution.h \
				include/parsing.h include/utils.h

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
	@$(RM) $(OBJ) $(BIN)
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
