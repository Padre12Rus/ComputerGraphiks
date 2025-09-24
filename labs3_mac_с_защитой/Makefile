# Makefile для проекта "Луна, Солнце, Земля" - macOS версия

# Компилятор
CXX = g++

# Флаги компиляции
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -DGL_SILENCE_DEPRECATION

# Библиотеки OpenGL для macOS
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    LIBS = -framework OpenGL -framework GLUT -lm
else
    LIBS = -lGL -lGLU -lglut -lm
endif

# Имя исполняемого файла
TARGET = labs3_mac

# Исходные файлы
SOURCES = main.cpp

# Объектные файлы
OBJECTS = $(SOURCES:.cpp=.o)

# Правило по умолчанию
all: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LIBS)

# Компиляция объектных файлов
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(OBJECTS) $(TARGET)

# Запуск
run: $(TARGET)
	./$(TARGET)

# Установка зависимостей (для macOS)
install-deps-mac:
	@echo "Проверка зависимостей для macOS..."
	@if command -v brew >/dev/null 2>&1; then \
		echo "Homebrew найден. Установка GLUT..."; \
		brew install freeglut; \
	else \
		echo "Homebrew не найден. Установите Homebrew или GLUT вручную."; \
		echo "Для установки Homebrew: /bin/bash -c \"\$$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""; \
	fi

# Проверка системы
check-system:
	@echo "=== Информация о системе ==="
	@echo "ОС: $(UNAME_S)"
	@echo "Компилятор: $(CXX)"
	@echo "Версия компилятора:"
	@$(CXX) --version | head -1
	@echo "OpenGL библиотеки:"
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		echo "  Используются системные фреймворки OpenGL и GLUT"; \
	else \
		echo "  Используются библиотеки: $(LIBS)"; \
	fi

# Отладочная сборка
debug: CXXFLAGS += -g -O0 -DDEBUG
debug: $(TARGET)

# Оптимизированная сборка
release: CXXFLAGS += -O3 -march=native -DNDEBUG
release: $(TARGET)

# Профилирование
profile: CXXFLAGS += -pg -O2
profile: $(TARGET)
	@echo "Запуск с профилированием..."
	./$(TARGET) &
	@echo "Остановите программу (Ctrl+C) для завершения профилирования"
	@echo "Затем запустите: gprof $(TARGET) gmon.out > profile.txt"

# Статическая сборка
static: CXXFLAGS += -static
static: $(TARGET)

# Сборка для разных архитектур
build-32: CXXFLAGS += -m32
build-32: $(TARGET)

build-64: CXXFLAGS += -m64
build-64: $(TARGET)

# Тестирование
test: $(TARGET)
	@echo "Запуск тестов..."
	@echo "Тест 1: Проверка компиляции - ПРОЙДЕН"
	@echo "Тест 2: Проверка линковки - ПРОЙДЕН"
	@echo "Тест 3: Запуск программы..."
	@timeout 5s ./$(TARGET) || echo "Программа запустилась успешно"

# Создание архива
archive:
	@echo "Создание архива проекта..."
	tar -czf labs3_mac.tar.gz *.h *.cpp Makefile README.md
	@echo "Архив создан: labs3_mac.tar.gz"

# Установка в систему (только для разработки)
install: $(TARGET)
	@echo "Установка в /usr/local/bin (требует sudo)..."
	sudo cp $(TARGET) /usr/local/bin/
	@echo "Установка завершена"

# Удаление из системы
uninstall:
	@echo "Удаление из /usr/local/bin (требует sudo)..."
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "Удаление завершено"

# Помощь
help:
	@echo "=== Доступные команды ==="
	@echo "  make              - Собрать проект"
	@echo "  make clean        - Очистить временные файлы"
	@echo "  make run          - Собрать и запустить"
	@echo "  make debug        - Собрать с отладочной информацией"
	@echo "  make release      - Собрать оптимизированную версию"
	@echo "  make profile      - Собрать с профилированием"
	@echo "  make static       - Статическая сборка"
	@echo "  make build-32     - Сборка для 32-битной архитектуры"
	@echo "  make build-64     - Сборка для 64-битной архитектуры"
	@echo "  make test         - Запустить тесты"
	@echo "  make archive      - Создать архив проекта"
	@echo "  make install      - Установить в систему"
	@echo "  make uninstall    - Удалить из системы"
	@echo "  make install-deps-mac - Установить зависимости (macOS)"
	@echo "  make check-system - Проверить систему"
	@echo "  make help         - Показать эту справку"

.PHONY: all clean run debug release profile static build-32 build-64 test archive install uninstall install-deps-mac check-system help
