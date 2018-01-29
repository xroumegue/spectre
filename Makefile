CFLAGS=-O0
spectre: src/spectre.o
	$(CC) -o $@ $<

.PHONY: clean
clean:
	rm -f spectre src/spectre.o