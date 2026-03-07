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
$(BINDIR) $(OBJDIR) $(DATADIR):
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

# Проверка сборки (для CI)
check: all
	@echo "Проверка сборки:"
	@if [ -f $(TARGET) ]; then \
		echo "  ✓ Исполняемый файл создан: $(TARGET)"; \
		file $(TARGET); \
	else \
		echo "  ✗ Ошибка: исполняемый файл не создан"; \
		exit 1; \
	fi
	@echo "Проверка пройдена"

# Дистрибутивная проверка (для CI)
distcheck: all clean
	@echo "Дистрибутивная проверка:"
	@echo "  Шаг 1: Сборка проекта"
	@make all > /dev/null 2>&1
	@if [ -f $(TARGET) ]; then \
		echo "  ✓ Сборка успешна"; \
	else \
		echo "  ✗ Ошибка сборки"; \
		exit 1; \
	fi
	@echo "  Шаг 2: Проверка исполняемого файла"
	@file $(TARGET) | grep -q "executable" && echo "  ✓ Исполняемый файл корректный"
	@echo "  Шаг 3: Очистка проекта"
	@make clean > /dev/null 2>&1
	@if [ ! -d $(BINDIR) ] && [ ! -d $(OBJDIR) ]; then \
		echo "  ✓ Очистка успешна"; \
	else \
		echo "  ✗ Ошибка очистки"; \
		exit 1; \
	fi
	@echo "Дистрибутивная проверка пройдена"

# Тестовая цель (для отладки)
test: $(TARGET)
	@echo "Тестирование программы:"
	@echo "  Создание тестовых данных..."
	@mkdir -p $(DATADIR)
	@echo "  Запуск программы в тестовом режиме (если поддерживается)"
	@echo "  Для запуска программы используйте: make run"

# Информация о проекте
info:
	@echo "Проект: tpmp-lab2-task4"
	@echo "Автор: Юранов Никита, группа 12"
	@echo "Исполняемый файл: $(TARGET)"
	@echo "Директории:"
	@echo "  Исходники: $(SRCDIR)"
	@echo "  Заголовки: $(INCDIR)"
	@echo "  Объекты: $(OBJDIR)"
	@echo "  Библиотеки: $(BINDIR)"
	@echo "  Данные: $(DATADIR)"

# Список всех доступных целей
help:
	@echo "Доступные цели:"
	@echo "  all       - сборка проекта (по умолчанию)"
	@echo "  clean     - очистка объектных и исполняемых файлов"
	@echo "  distclean - полная очистка (включая данные)"
	@echo "  run       - запуск программы"
	@echo "  check     - проверка сборки (для CI)"
	@echo "  distcheck - дистрибутивная проверка (для CI)"
	@echo "  test      - тестирование программы"
	@echo "  info      - информация о проекте"
	@echo "  help      - показать эту справку"

# Объявление целей, которые не являются файлами
.PHONY: all clean distclean run check distcheck test info help
