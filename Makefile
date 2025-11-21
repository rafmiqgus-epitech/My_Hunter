NAME := my_hunter
CC = epiclang
CFLAGS = -I./include -Wall -Wextra -Werror $(shell pkg-config --cflags csfml-graphics csfml-window csfml-system csfml-audio)
LDFLAGS = -L./lib -lmy -Wall -Wextra -Werror $(shell pkg-config --libs csfml-graphics csfml-window csfml-system csfml-audio)
TEST_FLAGS = -lcriterion --coverage -o unit_tests

SRCS_DIR := src
SRCS := main.c \
        $(SRCS_DIR)/initiallizing.c \
		$(SRCS_DIR)/sprites.c \
		$(SRCS_DIR)/game.c \
		$(SRCS_DIR)/cleaning.c

OBJS_DIR := obj
OBJS := $(SRCS:%.c=$(OBJS_DIR)/%.o)

TEST_DIR := tests
TESTS :=

LIB := libmy.a
LIB_DIR := lib
LIB_SUB_DIR := $(LIB_DIR)/my

all: $(OBJS)
	$(MAKE) -C lib/my
	$(CC) $(OBJS) $(CFLAGS) -o $(NAME) $(LDFLAGS)

$(LIB_SUB_DIR)/$(LIB):
	$(MAKE) -C $(LIB_SUB_DIR)

$(OBJS_DIR)/%.o: %.c $(LIB_SUB_DIR)/$(LIB)
	@mkdir -p $(OBJS_DIR)
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

lib: $(PIC_OBJS)
	$(CC) -shared -o $(SHARED_LIB) $(PIC_OBJS) $(FLAGS)

tests_run: $(OBJS_DIR)/utils.o $(LIB_DIR)/$(LIB)
	$(CC) $(OBJS_DIR)/utils.o $(TESTS) $(TEST_FLAGS)
	./unit_tests; rc=$$?; rm -f unit_tests*; exit $$rc

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)
	rm -rf $(TEST_DIR)/unit_tests*

re: fclean all
	$(MAKE) re -C lib/my
