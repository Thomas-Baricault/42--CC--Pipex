NAME = pipex

CC = cc
FLAGS = -Wall -Wextra -Werror

LIBFT = libft/libft.a

SRCS =	errors.c \
		io.c \
		pipex.c \
		run.c
OBJS = $(SRCS:.c=.o)

SRCS_BONUS =	errors.c \
				io.c \
				pipex_bonus.c \
				run.c
OBJS_BONUS = $(SRCS_BONUS:.c=.o)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS) -Llibft -lft

bonus: $(OBJS_BONUS) $(LIBFT)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS_BONUS) -Llibft -lft

$(LIBFT):
	make -C libft all

%.o: %.c
	$(CC) $(FLAGS) -o $@ -c $<

all: $(NAME)

clean:
	make -C libft clean
	rm -f $(OBJS) $(OBJS_BONUS)

fclean: clean
	make -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
