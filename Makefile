
CC = gcc
CFLAGS = -Wall -Wextra -I./include -fPIC
LDFLAGS_STATIC = -L./build
LDFLAGS_DYNAMIC = -ldl

SRC_DIR = programs
LIB_DIR = lib
BUILD_DIR = build

.PHONY: all clean run_naive run_sieve run_dynamic #Даже если файл существует

all: directories libs static_naive static_sieve dynamic

# Создаем директории
directories:
	mkdir -p $(BUILD_DIR)

libs: directories
	# Наивная + пузырьковая
	$(CC) $(CFLAGS) -shared $(LIB_DIR)/naive_bubble.c -o $(BUILD_DIR)/libnaive_bubble.so
	# Решето + быстрая
	$(CC) $(CFLAGS) -shared $(LIB_DIR)/sieve_quick.c -o $(BUILD_DIR)/libsieve_quick.so
	# Создаем ссылки в build для удобства
	cd $(BUILD_DIR) && ln -sf libnaive_bubble.so libnaive_bubble.so.1
	cd $(BUILD_DIR) && ln -sf libsieve_quick.so libsieve_quick.so.1

# Статическая программа с НАИВНОЙ реализацией
static_naive: directories libs
	$(CC) $(CFLAGS) $(SRC_DIR)/static_program.c \
		$(LDFLAGS_STATIC) -lnaive_bubble \
		-o $(BUILD_DIR)/static_naive

# Статическая программа с РЕШЕТОМ
static_sieve: directories libs
	$(CC) $(CFLAGS) -DUSE_SIEVE_VERSION $(SRC_DIR)/static_program.c \
		$(LDFLAGS_STATIC) -lsieve_quick \
		-o $(BUILD_DIR)/static_sieve

# Динамическая программа
dynamic: directories
	$(CC) $(CFLAGS) $(SRC_DIR)/dynamic_program.c \
		$(LDFLAGS_DYNAMIC) -o $(BUILD_DIR)/dynamic_program

# Запуск программ
run_naive: static_naive
	cd $(BUILD_DIR) && LD_LIBRARY_PATH=. ./static_naive

run_sieve: static_sieve
	cd $(BUILD_DIR) && LD_LIBRARY_PATH=. ./static_sieve

run_dynamic: dynamic libs
	cd $(BUILD_DIR) && LD_LIBRARY_PATH=. ./dynamic_program

# Очистка
clean:
	rm -rf $(BUILD_DIR)
	rm -f *.so *.so.*

