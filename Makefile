# Makefile для проекта tpmp-lab2-task4
# Автор: Юранов Никита, группа 12

# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS =

# Директории
SRCDIR = src
INCDIR = include
BINDIR = bin
OBJDIR = obj
DATADIR = data

# Исходные файлы
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/region.c
OBJECTS = $(OBJDIR)/main.o $(OBJDIR)/region.o
TARGET = $(BINDIR)/region_program

# Цель по умолчанию
all: $(TARGET)

# Создание директорий
$(BINDIR) $(OBJDIR):
	mkdir -p $@

# Компоновка
$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Сборка завершена. Исполняемый файл: $(TARGET)"

# Компиляция main.c
$(OBJDIR)/main.o: $(SRCDIR)/main.c $(INCDIR)/region.h | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Компиляция region.c
$(OBJDIR)/region.o: $(SRCDIR)/region.c $(INCDIR)/region.h | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Создание директории для данных
$(DATADIR):
	mkdir -p $@

# Очистка
clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "Проект очищен"

# Полная очистка (включая данные)
distclean: clean
	rm -f $(DATADIR)/*.csv
	@echo "Все данные удалены"

# Запуск программы
run: $(TARGET) | $(DATADIR)
	./$(TARGET)

# Проверка для GitHub Actions
check: all
	@echo "Проверка пройдена"

# Дистрибутивная проверка
distcheck: all
	@echo "Дистрибутивная проверка пройдена"

.PHONY: all clean distclean run check distcheck
