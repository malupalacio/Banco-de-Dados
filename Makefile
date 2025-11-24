
TARGET = escalona

# Lista de arquivos-fonte
SRCS = escalona.c grafo.c lista.c seriabilidade_conflito.c visao_equivalente.c
# Adicionar visao_equivalente.c na linha de cima para compilar tudo

OBJS = $(SRCS:.c=.o)

CC = gcc
CFLAGS = -Wall -g


all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Regra para limpar arquivos compilados
clean:
	rm -f $(TARGET) *.o
