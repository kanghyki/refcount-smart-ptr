NAME	:= smart_ptr

INC_PATH 		:= ./
SRC_PATH 		:= ./
SRCS 			:= main.cpp
SRCS_WITH_PATH	:= $(addprefix $(SRC_PATH)/, $(SRCS))
OBJS			:= $(SRCS:.cpp=.o)

CXX				:= c++
CXXFLAGS		:= -Wall -Wextra -Werror -std=c++11
CPPFLAGS		:= -I $(INC_PATH)

all: $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re:
	make fclean
	make all

.PHONY: all clean fclean re
