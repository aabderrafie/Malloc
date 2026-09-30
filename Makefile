CC = cc
CFLAGS = -Wall -Wextra -Werror -fPIC -Iincludes -pthread

ifeq ($(HOSTTYPE),)
HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME = libft_malloc_$(HOSTTYPE).so
LINK = libft_malloc.so

src = $(wildcard src/*.c)
obj = $(src:.c=.o)

all: $(NAME)

$(NAME): $(obj)
	$(CC) -shared -pthread -o $(NAME) $(obj)
	ln -sf $(NAME) $(LINK)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(obj)

fclean: clean
	rm -f $(NAME) $(LINK)

re: fclean all

.PHONY: all clean fclean re