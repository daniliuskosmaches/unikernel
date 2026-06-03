# Имя финального бинарника
TARGET = my_program

# Компилятор и флаги C++
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

# Имя папки с Rust (поменяй на свою, если будет другая)
RUST_DIR = ./rust_project
CARGO_TOML = $(RUST_DIR)/Cargo.toml

# Исходники C++
CXX_SOURCES = $(wildcard *.cpp)
OBJS = $(CXX_SOURCES:.cpp=.o)

# Инициализируем переменные для сборки
LIBS =
RUST_TARGET =

# --- ТУТ ПРОИСХОДИТ МАГИЯ/ПРОВЕРКА ---
# wildcard проверяет, существует ли файл Cargo.toml
ifneq ($(wildcard $(CARGO_TOML)),)
    # Если Rust-проект найден:
    RUST_LIB = $(RUST_DIR)/target/release/libmy_rust_lib.a
    CXXFLAGS += -DWITH_RUST -I$(RUST_DIR)/target
    LIBS += $(RUST_LIB) -lpthread -ldl
    RUST_TARGET = $(RUST_LIB)
    MSG = "--> [RUST НАЙДЕН]: Собираем C++ вместе с Rust..."
else
    # Если Rust-проекта нет:
    MSG = "--> [RUST НЕ НАЙДЕН]: Собираем только чистый C++..."
endif

.PHONY: all clean run print_msg

all: print_msg $(TARGET)

# Просто выводит в консоль статус перед сборкой
print_msg:
	@echo $(MSG)

# Сборка бинарника
$(TARGET): $(OBJS) $(RUST_TARGET)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LIBS)

# Компиляция C++
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Сборка Rust (вызовется только если RUST_TARGET не пустой)
$(RUST_DIR)/target/release/libmy_rust_lib.a:
	@echo "--> Запуск Cargo..."
	cd $(RUST_DIR) && cargo build --release

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
	@if [ -f $(CARGO_TOML) ]; then cd $(RUST_DIR) && cargo clean; fi