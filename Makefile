
# CC = gcc
# FLAGS = -I ./NtyCo/core/ -I /usr/include/jemalloc -L /usr/lib/jemalloc -L ./NtyCo/ -lntyco -lpthread -luring -ldl -ljemalloc 
# SRCS = kvstore.c ntyco.c proactor.c reactor.c kvs_array.c kvs_rbtree.c kvs_hash.c peer.c memory_pool.c
# TESTCASE_SRCS = testcase.c
# TARGET = kvstore
# SUBDIR = ./NtyCo/
# TESTCASE = testcase

# OBJS = $(SRCS:.c=.o)


# all: $(SUBDIR) $(TARGET) $(TESTCASE)

# $(SUBDIR): ECHO
# 	make -C $@

# ECHO:
# 	@echo $(SUBDIR)

# $(TARGET): $(OBJS) 
# 	$(CC) -o $@ $^ $(FLAGS)

# $(TESTCASE): $(TESTCASE_SRCS)
# 	$(CC) -o $@ $^

# %.o: %.c
# 	$(CC) $(FLAGS) -c $^ -o $@

# clean: 
# 	rm -rf $(OBJS) $(TARGET) $(TESTCASE)


NtyCo = ./NtyCo
test = ./test




SRC_DIR = ./src
OBJ_DIR = ./objs
TARGET_DIR = ./bin
INCLUDE_DIR = ./include

CC = gcc
TARGET = $(TARGET_DIR)/kvstore
FLAGS = -g -Wall
INCLUDE = -I $(INCLUDE_DIR) -I ./NtyCo/core/ -I /usr/include/jemalloc
LIB = -L ./NtyCo/ -L /usr/lib/jemalloc -lpthread -luring -ldl -lntyco -ljemalloc
SRCS = $(shell find $(SRC_DIR) -name "*.c")
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

all: $(NtyCo) $(test) $(OBJ_DIR) $(TARGET_DIR) $(TARGET)

$(test):ECHO
	make -C ./test
$(NtyCo):ECHO
	make -C ./NtyCo
ECHO:
	@echo $(test) $(NtyCo)
$(TARGET): $(OBJS)
	$(CC) $(FLAGS) -o $@ $^ $(INCLUDE) $(LIB)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(FLAGS) -c $^ -o $@ $(INCLUDE) $(LIB)
$(OBJ_DIR) $(TARGET_DIR):
	mkdir -p $@
clean:
	rm -rf $(OBJ_DIR)/* $(TARGET_DIR)/*
	make clean -C ./NtyCo
	make clean -C ./test