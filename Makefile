NAME	= codexion

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread

SRCS	= parse_config.c \
		  setup_simulation.c \
		  create_simulation.c \
		  create_coders.c \
		  coder_routine.c \
		  step.c \
		  dongles.c \
		  heap.c \
		  moov_heap.c \
		  display_log.c \
		  helpers_function.c \
		  cleanup.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re