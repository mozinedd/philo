NAME = philo

CC =	cc
CFLAGS = -Wall -Wextra -Werror -Iincludes # -g3 -fsanitize=thread

SOURCE = pars.c main.c ft_strcmp.c helpers.c monitor.c philo_routine.c
OBJS=$(SOURCE:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

philo/%.o: philo/%.c includes/philo.h
	$(CC) $(CFLAGS) -c $< -o $@ 

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re