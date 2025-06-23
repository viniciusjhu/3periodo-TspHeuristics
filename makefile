# Nome do programa executavel
NOME_EXECUTAVEL = pcv

# Compilador
CC = gcc

# Diretorios
DIR_FONTE = ./fonte
DIR_OBJETOS = ./objetos

# Flags de compilacao
CFLAGS = -Wall -O2 -g -I$(DIR_FONTE)

# Flags de linkagem
LDFLAGS = -lm

# Detecta todos os arquivos .c na pasta fonte
FONTES_C = $(wildcard $(DIR_FONTE)/*.c)

# Gera os nomes dos arquivos-objeto (.o) correspondentes
ARQUIVOS_OBJETO = $(patsubst $(DIR_FONTE)/%.c, $(DIR_OBJETOS)/%.o, $(FONTES_C))

# Regra padrao: compila o executavel
all: $(NOME_EXECUTAVEL)

# Regra para criar o executavel final a partir dos arquivos .o
$(NOME_EXECUTAVEL): $(ARQUIVOS_OBJETO)
	@echo "Linkando os arquivos objeto para criar o executável..."
	$(CC) $^ -o $@ $(LDFLAGS)
	@echo "Programa '$(NOME_EXECUTAVEL)' criado com sucesso!"

# Regra genérica para compilar .c para .o
$(DIR_OBJETOS)/%.o: $(DIR_FONTE)/%.c
	@mkdir -p $(DIR_OBJETOS)
	@echo "Compilando $< -> $@"
	$(CC) $(CFLAGS) -c $< -o $@

# Regra para limpar os arquivos gerados
.PHONY: clean
clean:
	@echo "Limpando arquivos compilados..."
	@rm -rf $(DIR_OBJETOS) $(NOME_EXECUTAVEL) *.txt
	@echo "Limpeza concluída."