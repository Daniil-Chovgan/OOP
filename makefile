CC = g++
CFLAGS = -Wall

CODE_PATH = ./code/
REPORT_PATH = ./report/

# Ищем все файлы с расширением .cpp в папке ./code/
vpath %.cpp $(CODE_PATH)

CODE_TARGETS = task-1 task-2
REPORT_TARGETS = $(REPORT_PATH)report.pdf

# Вспомогательная переменная с полными путями для Make
CODE_BINS = $(addprefix $(CODE_PATH), $(CODE_TARGETS))
CPP_SRCS = $(wildcard $(CODE_PATH)*.cpp)

# Сборка всех файлов
all: $(CODE_BINS) $(REPORT_TARGETS)

# Компилирует все .cpp файлы
%: %.cpp
	$(CC) $(CFLAGS) $< -o $@

$(REPORT_PATH)%.pdf: $(REPORT_PATH)%.typ $(CPP_SRCS)
	typst compile $< $@ --root ..

# Очистка
clean:
	rm -f $(CODE_BINS) $(REPORT_PATH)*.pdf

.PHONY: all clean
