NAME = btc

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g
INC_PATH = includes
CPPFLAGS = -I$(INC_PATH)

SRC_PATH = src
SRCS = $(addprefix $(SRC_PATH)/, main.cpp BitcoinExchange.cpp)
OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	@echo "compiling..."
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@echo "removing object files..."
	rm -f $(OBJS)

fclean: clean
	@echo "removing executable..."
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re