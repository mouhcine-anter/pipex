MANDATORY_SRC = Mandatorie/ft_split.c\
				Mandatorie/main.c\
				Mandatorie/parsing_utilities.c\
				Mandatorie/parsing.c\
				Mandatorie/path_treat.c\
				Mandatorie/pipex_exucution.c\
				Mandatorie/pipex.c
CC = cc
FLAGES =  -Wall -Wextra -Werror
RM = rm -f
NAME = pipex

all : $(NAME)`

%.o : %.c
	$(CC) $(FLAGES) -c $< -o $@

MANDATORY_OBJS = $(MANDATORY_SRC: .c=.o)

$(NAME) : $(MANDATORY_OBJS)
		$(CC) $(FLAGES) $(MANDATORY_OBJS) -o $(NAME)

$(MANDATORY_OBJS) :Mandatorie/pipex.h

clean : 
	$(RM) $(MANDATORY_OBJS)

fclean : clean
		$(RM) $(NAME)

re : fclean all

.PHONY: clean
