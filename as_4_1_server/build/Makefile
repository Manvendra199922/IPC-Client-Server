BIN_DIR = ../bin/as_4_1_server
BIN = ../bin
SRC_DIR = ../src
INC = -I "../include"

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm
QUITE = @

C_FILES = $(wildcard $(SRC_DIR)/*.c)
O_FILES = $(patsubst %.c, %.o, $(C_FILES))

all : $(BIN_DIR)

$(BIN_DIR) : $(O_FILES)
	$(QUITE)mkdir -p $(BIN)
	$(QUITE)$(CC) $(INC) $(CFLAGS) -o $@ $^ -lpthread

$(SRC_DIR)/%.o : $(SRC_DIR)/%.c
	$(QUITE)$(CC) $(INC) $(CFLAGS) -c $< -o $@

clean :
	$(QUITE)rm -rf $(BIN) $(SRC_DIR)/*.o
