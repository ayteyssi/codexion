CC = cc

NAME = codexion

INC_DIR = ./

INC = ${INC_DIR}codexion.h

SRCS =	main.c						\
		parsing.c					\
		initialization.c			\
		initialization2.c			\
		tasks.c						\
		tasks_utils.c				\
		monitoring.c				\
		schedulers.c				\
		dongles_management.c		\
		dongles_management_utils.c

OBJS = ${SRCS:.c=.o}

CFLAGS = -Wall -Werror -Wextra -pthread -g3 -I${INC_DIR}

all: ${NAME}

${NAME}: ${OBJS} ${INC}
		${CC} ${CFLAGS} -o ${NAME} ${OBJS}

%.o: %.c ${INC}
		${CC} ${CFLAGS} -o $@ -c $<

clean:
		@rm -f ${OBJS}

fclean: clean
		@rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re