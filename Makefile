##
## EPITECH PROJECT, 2023
## B-CCP-400-MAR-4-1-theplazza-mathieu.bonnieu
## File description:
## Makefile
##

SRC		=	src/*.cpp

NAME	=	plazza

all:
	g++ $(SRC) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all
