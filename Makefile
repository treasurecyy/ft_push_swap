NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = 	ft_calloc.c \
		ft_isdigit.c \
		ft_memcpy.c \
		ft_memmove.c \
		ft_printf.c \
		printf_helpers.c \
		printf_helpers2.c \
		ps_helpers.c \
		ps_main.c \
		ps_operations.c \
		ps_operations2.c \
		ps_operations3.c \
		ps_parse_flags.c \
		ps_parsing.c \
		ps_radix_sort.c \
		ps_sort.c \
		ft_bzero.c \
		ft_memset.c

OBJS = $(SRCS:.c=.o)
HEADER =	push_swap.h\
			libft.h\
			ft_printf.h

CPPFLAGS = -I.

RM = rm -f



all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS)  $(OBJS) -o $(NAME) 

%.o : %.c $(HEADER)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re