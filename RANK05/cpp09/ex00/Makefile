NAME			=	btc

SOURCES			=	source/main.cpp \
					source/BitcoinExchange.cpp

HEADERS			=	include/BitcoinExchange.hpp

OBJECTS			=	$(SOURCES:.cpp=.o)

C++				=	c++

FLAGS			=	-Wall -Werror -Wextra -pedantic -std=c++98

HEADER			=	-Iinclude

RM				=	rm -f

all:			$(NAME)

$(NAME):		$(OBJECTS)
				$(C++) $(HEADER) $(FLAGS) $(OBJECTS) -o $(NAME)

%.o: %.cpp $(HEADERS) Makefile
				$(C++) $(HEADER) $(FLAGS) -c $< -o $@

clean:
				$(RM) $(OBJECTS)

fclean:			clean
				$(RM) $(NAME)

re:				fclean
				$(MAKE) all

.PHONY:			all clean fclean re
