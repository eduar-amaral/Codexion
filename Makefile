NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -I includes

SRC_DIR		= src
OBJ_DIR		= obj

SRCS		= main.c \
			  core/cleanup.c \
			  core/errors.c \
			  core/init.c \
			  parsing/parsing.c \
			  scheduler/acquire.c \
			  scheduler/dispatch.c \
			  scheduler/heap_order.c \
			  scheduler/heap.c \
			  scheduler/queue.c \
			  scheduler/wait.c \
			  sim/coder.c \
			  sim/run.c \
			  sim/monitor.c \
			  sim/progress.c \
			  sync/dongle.c \
			  utils/log.c \
			  utils/time.c

OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c includes/codexion.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
