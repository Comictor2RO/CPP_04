NAME = materia

CC = g++
CFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS = AMateria.cpp Ice.cpp Cure.cpp Character.cpp main.cpp MateriaSource.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)


clean:
	@rm -f $(OBJS)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re