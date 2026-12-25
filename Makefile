NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = ft_printf.c ft_putaddress.c ft_putchar.c ft_puthexlow.c \
	ft_puthexupp.c ft_putnbr.c ft_putstr.c ft_putunbr.c
OBJC = $(SRCS:.c=.o)

all: $(NAME)
	
$(NAME): $(OBJC)
	ar rcs $(NAME) $(OBJC)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJC)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re