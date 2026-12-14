CC = cc
CFLAGS = -Wall -Wextra
FONTES = quebra-cabeca.c
EXEC = quebra-cabeca

$(EXEC): $(FONTES)
	$(CC) $(CFLAGS) $(FONTES) -o $(EXEC)

run: $(EXEC)
	./$(EXEC)

debug: $(FONTES)
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined $(FONTES) -o $(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: run clean
